#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"
#include "grainengine_cids.h"

namespace GrainEngine {

class GrainEngineController : public Steinberg::Vst::EditController {
public:
    GrainEngineController() = default;
    ~GrainEngineController() override = default;

    static Steinberg::FUnknown* createInstance(void*) {
        return static_cast<Steinberg::Vst::IEditController*>(new GrainEngineController());
    }

    // EditController interface
    Steinberg::tresult PLUGIN_API initialize(Steinberg::FUnknown* context) override;
    Steinberg::tresult PLUGIN_API terminate() override;

    // State
    Steinberg::tresult PLUGIN_API setComponentState(Steinberg::IBStream* state) override;

    // For future GUI implementation
    // Steinberg::IPlugView* PLUGIN_API createView(Steinberg::FIDString name) override;
};

} // namespace GrainEngine
