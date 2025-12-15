#include "grainengine_controller.h"

#include "base/source/fstreamer.h"
#include "pluginterfaces/base/ibstream.h"
#include "vstgui/plugin-bindings/vst3editor.h"

using namespace Steinberg;
using namespace Steinberg::Vst;
using namespace VSTGUI;

namespace GrainEngine {

tresult PLUGIN_API GrainEngineController::initialize(FUnknown* context) {
    tresult result = EditController::initialize(context);
    if (result != kResultOk) {
        return result;
    }

    //--- Master Parameters ---
    parameters.addParameter(STR16("Master Gain"), STR16("%"), 0, 1.0, ParameterInfo::kCanAutomate,
                            kParamMasterGain);

    parameters.addParameter(STR16("Dry/Wet Mix"), STR16("%"), 0, 1.0, ParameterInfo::kCanAutomate,
                            kParamMasterMix);

    //--- Grain Parameters ---
    parameters.addParameter(STR16("Grain Rate"), STR16("Hz"), 0, 0.5, ParameterInfo::kCanAutomate,
                            kParamGrainRate);

    parameters.addParameter(STR16("Grain Size"), STR16("ms"), 0, 0.1, ParameterInfo::kCanAutomate,
                            kParamGrainSize);

    parameters.addParameter(STR16("Position"), STR16("%"), 0, 0.0, ParameterInfo::kCanAutomate,
                            kParamGrainPosition);

    parameters.addParameter(STR16("Position Random"), STR16("%"), 0, 0.0,
                            ParameterInfo::kCanAutomate, kParamGrainPositionRandom);

    parameters.addParameter(STR16("Pitch"), STR16("st"), 0, 0.5, ParameterInfo::kCanAutomate,
                            kParamGrainPitch);

    parameters.addParameter(STR16("Pitch Random"), STR16("st"), 0, 0.0, ParameterInfo::kCanAutomate,
                            kParamGrainPitchRandom);

    parameters.addParameter(STR16("Pan"), STR16(""), 0, 0.5, ParameterInfo::kCanAutomate,
                            kParamGrainPan);

    parameters.addParameter(STR16("Pan Random"), STR16(""), 0, 0.0, ParameterInfo::kCanAutomate,
                            kParamGrainPanRandom);

    //--- Envelope Parameters ---
    parameters.addParameter(STR16("Grain Attack"), STR16("%"), 0, 0.1, ParameterInfo::kCanAutomate,
                            kParamGrainAttack);

    parameters.addParameter(STR16("Grain Decay"), STR16("%"), 0, 0.0, ParameterInfo::kCanAutomate,
                            kParamGrainDecay);

    parameters.addParameter(STR16("Grain Sustain"), STR16("%"), 0, 1.0, ParameterInfo::kCanAutomate,
                            kParamGrainSustain);

    parameters.addParameter(STR16("Grain Release"), STR16("%"), 0, 0.1, ParameterInfo::kCanAutomate,
                            kParamGrainRelease);

    //--- Filter Parameters ---
    parameters.addParameter(STR16("Filter Cutoff"), STR16("Hz"), 0, 1.0,
                            ParameterInfo::kCanAutomate, kParamFilterCutoff);

    parameters.addParameter(STR16("Filter Resonance"), STR16("%"), 0, 0.0,
                            ParameterInfo::kCanAutomate, kParamFilterResonance);

    // Filter type (discrete parameter)
    StringListParameter* filterTypeParam =
        new StringListParameter(STR16("Filter Type"), kParamFilterType);
    filterTypeParam->appendString(STR16("Low Pass"));
    filterTypeParam->appendString(STR16("High Pass"));
    filterTypeParam->appendString(STR16("Band Pass"));
    filterTypeParam->appendString(STR16("Notch"));
    parameters.addParameter(filterTypeParam);

    //--- Modulation Parameters ---
    parameters.addParameter(STR16("LFO Rate"), STR16("Hz"), 0, 0.5, ParameterInfo::kCanAutomate,
                            kParamModLFORate);

    parameters.addParameter(STR16("LFO Depth"), STR16("%"), 0, 0.0, ParameterInfo::kCanAutomate,
                            kParamModLFODepth);

    // LFO shape (discrete parameter)
    StringListParameter* lfoShapeParam =
        new StringListParameter(STR16("LFO Shape"), kParamModLFOShape);
    lfoShapeParam->appendString(STR16("Sine"));
    lfoShapeParam->appendString(STR16("Triangle"));
    lfoShapeParam->appendString(STR16("Saw"));
    lfoShapeParam->appendString(STR16("Square"));
    lfoShapeParam->appendString(STR16("Random"));
    parameters.addParameter(lfoShapeParam);

    //--- Layer Selection ---
    StringListParameter* layerParam =
        new StringListParameter(STR16("Active Layer"), kParamActiveLayer);
    for (int i = 0; i < kMaxLayers; ++i) {
        char16 layerName[16];
        snprintf(reinterpret_cast<char*>(layerName), 16, "Layer %d", i + 1);
        layerParam->appendString(STR16("Layer")); // Simplified for now
    }
    parameters.addParameter(layerParam);

    return kResultOk;
}

tresult PLUGIN_API GrainEngineController::terminate() {
    return EditController::terminate();
}

tresult PLUGIN_API GrainEngineController::setComponentState(IBStream* state) {
    if (!state)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);

    // Read version
    int32 version = 0;
    if (!streamer.readInt32(version))
        return kResultFalse;

    // Read and set parameters
    float value;

    if (streamer.readFloat(value))
        setParamNormalized(kParamMasterGain, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamMasterMix, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainRate, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainSize, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainPosition, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainPositionRandom, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainPitch, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainPitchRandom, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainPan, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainPanRandom, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainAttack, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamGrainRelease, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamFilterCutoff, value);
    if (streamer.readFloat(value))
        setParamNormalized(kParamFilterResonance, value);

    int32 intValue;
    if (streamer.readInt32(intValue)) {
        setParamNormalized(kParamFilterType, intValue / float(kNumFilterTypes - 1));
    }

    return kResultOk;
}

IPlugView* PLUGIN_API GrainEngineController::createView(FIDString name) {
    if (FIDStringsEqual(name, ViewType::kEditor)) {
        auto* view = new VST3Editor(this, "view", "editor.uidesc");
        return view;
    }
    return nullptr;
}

} // namespace GrainEngine
