#include "grainengine_processor.h"
#include "grainengine_controller.h"
#include "grainengine_cids.h"
#include "version.h"

#include "public.sdk/source/main/pluginfactory.h"

#define stringPluginName GRAIN_ENGINE_NAME

using namespace Steinberg::Vst;
using namespace GrainEngine;

//-----------------------------------------------------------------------------
// Plugin factory definition
//-----------------------------------------------------------------------------

BEGIN_FACTORY_DEF(GRAIN_ENGINE_VENDOR,
                  GRAIN_ENGINE_URL,
                  GRAIN_ENGINE_EMAIL)

    //--- Processor ---
    DEF_CLASS2(INLINE_UID_FROM_FUID(kProcessorUID),
               PClassInfo::kManyInstances,
               kVstAudioEffectClass,
               stringPluginName,
               Vst::kDistributable,
               Vst::PlugType::kInstrumentSynth,
               GRAIN_ENGINE_VERSION_STRING,
               kVstVersionString,
               GrainEngineProcessor::createInstance)

    //--- Controller ---
    DEF_CLASS2(INLINE_UID_FROM_FUID(kControllerUID),
               PClassInfo::kManyInstances,
               kVstComponentControllerClass,
               stringPluginName "Controller",
               0,  // unused
               "",  // unused
               GRAIN_ENGINE_VERSION_STRING,
               kVstVersionString,
               GrainEngineController::createInstance)

END_FACTORY
