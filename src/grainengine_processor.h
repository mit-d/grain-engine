#pragma once

#include "public.sdk/source/vst/vstaudioeffect.h"
#include "grainengine_cids.h"
#include "dsp/grain_cloud.h"
#include "dsp/sample_buffer.h"

namespace GrainEngine {

class GrainEngineProcessor : public Steinberg::Vst::AudioEffect {
public:
    GrainEngineProcessor();
    ~GrainEngineProcessor() override;

    // AudioEffect interface
    static Steinberg::FUnknown* createInstance(void*) {
        return static_cast<Steinberg::Vst::IAudioProcessor*>(new GrainEngineProcessor());
    }

    // Initialization
    Steinberg::tresult PLUGIN_API initialize(Steinberg::FUnknown* context) override;
    Steinberg::tresult PLUGIN_API terminate() override;

    // Bus arrangement
    Steinberg::tresult PLUGIN_API setBusArrangements(Steinberg::Vst::SpeakerArrangement* inputs,
                                                     Steinberg::int32 numIns,
                                                     Steinberg::Vst::SpeakerArrangement* outputs,
                                                     Steinberg::int32 numOuts) override;

    // Activation
    Steinberg::tresult PLUGIN_API setActive(Steinberg::TBool state) override;
    Steinberg::tresult PLUGIN_API setupProcessing(Steinberg::Vst::ProcessSetup& setup) override;
    Steinberg::tresult PLUGIN_API
    canProcessSampleSize(Steinberg::int32 symbolicSampleSize) override;

    // Processing
    Steinberg::tresult PLUGIN_API process(Steinberg::Vst::ProcessData& data) override;

    // State persistence
    Steinberg::tresult PLUGIN_API setState(Steinberg::IBStream* state) override;
    Steinberg::tresult PLUGIN_API getState(Steinberg::IBStream* state) override;

protected:
    // Parameter values (normalized 0-1)
    float fMasterGain = 1.0f;
    float fMasterMix = 1.0f;

    // Grain parameters
    float fGrainRate = 0.5f;
    float fGrainSize = 0.1f;
    float fGrainPosition = 0.0f;
    float fGrainPositionRandom = 0.0f;
    float fGrainPitch = 0.5f; // 0.5 = no pitch shift
    float fGrainPitchRandom = 0.0f;
    float fGrainPan = 0.5f; // 0.5 = center
    float fGrainPanRandom = 0.0f;

    // Envelope
    float fGrainAttack = 0.1f;
    float fGrainDecay = 0.0f;
    float fGrainSustain = 1.0f;
    float fGrainRelease = 0.1f;

    // Filter
    float fFilterCutoff = 1.0f;
    float fFilterResonance = 0.0f;
    int32_t nFilterType = kFilterLowPass;

    // Modulation
    float fModLFORate = 0.5f;
    float fModLFODepth = 0.0f;
    int32_t nModLFOShape = kLFOSine;

    // Processing state
    double sampleRate = 44100.0;

    // DSP components
    std::unique_ptr<GrainCloud> grainCloud;
    std::unique_ptr<SampleBuffer> sampleBuffer;

    // Helper methods
    void processParameterChanges(Steinberg::Vst::IParameterChanges* paramChanges);
    void updateGrainCloudParameters();
};

} // namespace GrainEngine
