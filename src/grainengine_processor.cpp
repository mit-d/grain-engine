#include "grainengine_processor.h"

#include "base/source/fstreamer.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/vst/ivstevents.h"

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace GrainEngine {

GrainEngineProcessor::GrainEngineProcessor() {
    setControllerClass(kControllerUID);
}

GrainEngineProcessor::~GrainEngineProcessor() = default;

tresult PLUGIN_API GrainEngineProcessor::initialize(FUnknown* context) {
    tresult result = AudioEffect::initialize(context);
    if (result != kResultOk) {
        return result;
    }

    // Add stereo audio input (for sidechain/external source - optional)
    addAudioInput(STR16("Stereo In"), SpeakerArr::kStereo);

    // Add stereo audio output
    addAudioOutput(STR16("Stereo Out"), SpeakerArr::kStereo);

    // Add MIDI event input
    addEventInput(STR16("Event In"), 1);

    return kResultOk;
}

tresult PLUGIN_API GrainEngineProcessor::terminate() {
    grainCloud.reset();
    sampleBuffer.reset();
    return AudioEffect::terminate();
}

tresult PLUGIN_API GrainEngineProcessor::setBusArrangements(
    SpeakerArrangement* inputs, int32 numIns,
    SpeakerArrangement* outputs, int32 numOuts) {

    // Accept stereo output
    if (numOuts >= 1 && outputs[0] == SpeakerArr::kStereo) {
        return AudioEffect::setBusArrangements(inputs, numIns, outputs, numOuts);
    }
    return kResultFalse;
}

tresult PLUGIN_API GrainEngineProcessor::setActive(TBool state) {
    if (state) {
        // Allocate DSP resources
        sampleBuffer = std::make_unique<SampleBuffer>();
        grainCloud = std::make_unique<GrainCloud>(sampleRate, kMaxGrains);
        updateGrainCloudParameters();
    } else {
        // Free DSP resources
        grainCloud.reset();
        sampleBuffer.reset();
    }
    return AudioEffect::setActive(state);
}

tresult PLUGIN_API GrainEngineProcessor::setupProcessing(ProcessSetup& setup) {
    sampleRate = setup.sampleRate;
    return AudioEffect::setupProcessing(setup);
}

tresult PLUGIN_API GrainEngineProcessor::canProcessSampleSize(int32 symbolicSampleSize) {
    // Support 32-bit float processing
    if (symbolicSampleSize == kSample32) {
        return kResultTrue;
    }
    // Support 64-bit double processing
    if (symbolicSampleSize == kSample64) {
        return kResultTrue;
    }
    return kResultFalse;
}

tresult PLUGIN_API GrainEngineProcessor::process(ProcessData& data) {
    // Process parameter changes
    if (data.inputParameterChanges) {
        processParameterChanges(data.inputParameterChanges);
    }

    // Check if we have output buffers
    if (data.numOutputs < 1 || data.outputs[0].numChannels < 2) {
        return kResultOk;
    }

    // Get output buffers
    float* outL = data.outputs[0].channelBuffers32[0];
    float* outR = data.outputs[0].channelBuffers32[1];
    int32 numSamples = data.numSamples;

    // Clear output buffers
    for (int32 i = 0; i < numSamples; ++i) {
        outL[i] = 0.0f;
        outR[i] = 0.0f;
    }

    // Process MIDI events (for triggering grains)
    if (data.inputEvents) {
        int32 eventCount = data.inputEvents->getEventCount();
        for (int32 i = 0; i < eventCount; ++i) {
            Event event;
            if (data.inputEvents->getEvent(i, event) == kResultOk) {
                if (event.type == Event::kNoteOnEvent) {
                    // Note on - could trigger grain burst or set pitch
                    if (grainCloud) {
                        grainCloud->noteOn(event.noteOn.pitch, event.noteOn.velocity);
                    }
                } else if (event.type == Event::kNoteOffEvent) {
                    if (grainCloud) {
                        grainCloud->noteOff(event.noteOff.pitch);
                    }
                }
            }
        }
    }

    // Process grains
    if (grainCloud && sampleBuffer && sampleBuffer->hasData()) {
        grainCloud->process(outL, outR, numSamples, *sampleBuffer);
    }

    // Apply master gain
    for (int32 i = 0; i < numSamples; ++i) {
        outL[i] *= fMasterGain;
        outR[i] *= fMasterGain;
    }

    // Mark output as non-silent if we produced audio
    data.outputs[0].silenceFlags = 0;

    return kResultOk;
}

void GrainEngineProcessor::processParameterChanges(IParameterChanges* paramChanges) {
    int32 numParamsChanged = paramChanges->getParameterCount();

    for (int32 i = 0; i < numParamsChanged; ++i) {
        IParamValueQueue* paramQueue = paramChanges->getParameterData(i);
        if (paramQueue) {
            ParamValue value;
            int32 sampleOffset;
            int32 numPoints = paramQueue->getPointCount();

            // Get the last value in the queue
            if (paramQueue->getPoint(numPoints - 1, sampleOffset, value) == kResultTrue) {
                ParamID paramId = paramQueue->getParameterId();

                switch (paramId) {
                    case kParamMasterGain:
                        fMasterGain = static_cast<float>(value);
                        break;
                    case kParamMasterMix:
                        fMasterMix = static_cast<float>(value);
                        break;
                    case kParamGrainRate:
                        fGrainRate = static_cast<float>(value);
                        break;
                    case kParamGrainSize:
                        fGrainSize = static_cast<float>(value);
                        break;
                    case kParamGrainPosition:
                        fGrainPosition = static_cast<float>(value);
                        break;
                    case kParamGrainPositionRandom:
                        fGrainPositionRandom = static_cast<float>(value);
                        break;
                    case kParamGrainPitch:
                        fGrainPitch = static_cast<float>(value);
                        break;
                    case kParamGrainPitchRandom:
                        fGrainPitchRandom = static_cast<float>(value);
                        break;
                    case kParamGrainPan:
                        fGrainPan = static_cast<float>(value);
                        break;
                    case kParamGrainPanRandom:
                        fGrainPanRandom = static_cast<float>(value);
                        break;
                    case kParamGrainAttack:
                        fGrainAttack = static_cast<float>(value);
                        break;
                    case kParamGrainRelease:
                        fGrainRelease = static_cast<float>(value);
                        break;
                    case kParamFilterCutoff:
                        fFilterCutoff = static_cast<float>(value);
                        break;
                    case kParamFilterResonance:
                        fFilterResonance = static_cast<float>(value);
                        break;
                    case kParamFilterType:
                        nFilterType = static_cast<int32_t>(value * (kNumFilterTypes - 1) + 0.5);
                        break;
                    default:
                        break;
                }
            }
        }
    }

    updateGrainCloudParameters();
}

void GrainEngineProcessor::updateGrainCloudParameters() {
    if (!grainCloud) return;

    // Convert normalized values to actual values
    float rate = kMinGrainRate + fGrainRate * (kMaxGrainRate - kMinGrainRate);
    float size = kMinGrainSize + fGrainSize * (kMaxGrainSize - kMinGrainSize);
    float pitch = (fGrainPitch - 0.5f) * 48.0f; // -24 to +24 semitones
    float pan = (fGrainPan - 0.5f) * 2.0f;      // -1 to +1

    grainCloud->setGrainRate(rate);
    grainCloud->setGrainSize(size);
    grainCloud->setPosition(fGrainPosition);
    grainCloud->setPositionRandom(fGrainPositionRandom);
    grainCloud->setPitch(pitch);
    grainCloud->setPitchRandom(fGrainPitchRandom * 12.0f); // Up to 12 semitones random
    grainCloud->setPan(pan);
    grainCloud->setPanRandom(fGrainPanRandom);
    grainCloud->setEnvelope(fGrainAttack, fGrainRelease);
}

tresult PLUGIN_API GrainEngineProcessor::setState(IBStream* state) {
    IBStreamer streamer(state, kLittleEndian);

    // Read version
    int32 version = 0;
    if (!streamer.readInt32(version)) return kResultFalse;

    // Read parameters
    streamer.readFloat(fMasterGain);
    streamer.readFloat(fMasterMix);
    streamer.readFloat(fGrainRate);
    streamer.readFloat(fGrainSize);
    streamer.readFloat(fGrainPosition);
    streamer.readFloat(fGrainPositionRandom);
    streamer.readFloat(fGrainPitch);
    streamer.readFloat(fGrainPitchRandom);
    streamer.readFloat(fGrainPan);
    streamer.readFloat(fGrainPanRandom);
    streamer.readFloat(fGrainAttack);
    streamer.readFloat(fGrainRelease);
    streamer.readFloat(fFilterCutoff);
    streamer.readFloat(fFilterResonance);
    streamer.readInt32(nFilterType);

    updateGrainCloudParameters();

    return kResultOk;
}

tresult PLUGIN_API GrainEngineProcessor::getState(IBStream* state) {
    IBStreamer streamer(state, kLittleEndian);

    // Write version
    streamer.writeInt32(1);

    // Write parameters
    streamer.writeFloat(fMasterGain);
    streamer.writeFloat(fMasterMix);
    streamer.writeFloat(fGrainRate);
    streamer.writeFloat(fGrainSize);
    streamer.writeFloat(fGrainPosition);
    streamer.writeFloat(fGrainPositionRandom);
    streamer.writeFloat(fGrainPitch);
    streamer.writeFloat(fGrainPitchRandom);
    streamer.writeFloat(fGrainPan);
    streamer.writeFloat(fGrainPanRandom);
    streamer.writeFloat(fGrainAttack);
    streamer.writeFloat(fGrainRelease);
    streamer.writeFloat(fFilterCutoff);
    streamer.writeFloat(fFilterResonance);
    streamer.writeInt32(nFilterType);

    return kResultOk;
}

} // namespace GrainEngine
