#pragma once

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/vst/vsttypes.h"

namespace GrainEngine {

// Processor GUID
// {7A8B9C0D-1E2F-3A4B-5C6D-7E8F9A0B1C2D}
static const Steinberg::FUID kProcessorUID(0x7A8B9C0D, 0x1E2F3A4B, 0x5C6D7E8F, 0x9A0B1C2D);

// Controller GUID
// {1D2C3B4A-5E6F-7A8B-9C0D-1E2F3A4B5C6D}
static const Steinberg::FUID kControllerUID(0x1D2C3B4A, 0x5E6F7A8B, 0x9C0D1E2F, 0x3A4B5C6D);

// Parameter IDs
enum ParameterIDs : Steinberg::Vst::ParamID {
    // Master controls
    kParamMasterGain = 0,
    kParamMasterMix,

    // Grain parameters
    kParamGrainRate = 100,      // Grains per second
    kParamGrainSize,            // Duration of each grain in ms
    kParamGrainPosition,        // Playback position in sample (0-1)
    kParamGrainPositionRandom,  // Randomization of position
    kParamGrainPitch,           // Pitch shift in semitones
    kParamGrainPitchRandom,     // Pitch randomization
    kParamGrainPan,             // Stereo pan (-1 to 1)
    kParamGrainPanRandom,       // Pan randomization

    // Envelope parameters
    kParamGrainAttack = 200,    // Attack time (0-1 of grain)
    kParamGrainDecay,           // Decay time (0-1 of grain)
    kParamGrainSustain,         // Sustain level
    kParamGrainRelease,         // Release time

    // Filter parameters
    kParamFilterCutoff = 300,
    kParamFilterResonance,
    kParamFilterType,           // LP, HP, BP, Notch

    // Modulation sources (for future expansion)
    kParamModLFORate = 400,
    kParamModLFODepth,
    kParamModLFOShape,

    // Layer/slot selection (8 layers like The Mangle)
    kParamActiveLayer = 500,

    kNumParameters
};

// Filter types
enum FilterType {
    kFilterLowPass = 0,
    kFilterHighPass,
    kFilterBandPass,
    kFilterNotch,
    kNumFilterTypes
};

// LFO shapes
enum LFOShape {
    kLFOSine = 0,
    kLFOTriangle,
    kLFOSaw,
    kLFOSquare,
    kLFORandom,
    kNumLFOShapes
};

// Constants
constexpr int kMaxLayers = 8;           // 8 layers like The Mangle
constexpr int kMaxGrains = 128;         // Maximum simultaneous grains
constexpr float kMaxGrainSize = 1000.f; // Max grain size in ms
constexpr float kMinGrainSize = 1.f;    // Min grain size in ms
constexpr float kMaxGrainRate = 100.f;  // Max grains per second
constexpr float kMinGrainRate = 0.1f;   // Min grains per second

} // namespace GrainEngine
