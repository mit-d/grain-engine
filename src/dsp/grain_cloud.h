#pragma once

#include "grain.h"
#include "sample_buffer.h"
#include <vector>
#include <random>

namespace GrainEngine {

// Manages a cloud of grains for granular synthesis
class GrainCloud {
public:
    GrainCloud(double sampleRate, int maxGrains);
    ~GrainCloud() = default;

    // Set parameters
    void setGrainRate(float grainsPerSecond);
    void setGrainSize(float sizeMs);
    void setPosition(float normalizedPosition);
    void setPositionRandom(float amount);
    void setPitch(float semitones);
    void setPitchRandom(float semitones);
    void setPan(float pan);
    void setPanRandom(float amount);
    void setEnvelope(float attack, float release);

    // MIDI control
    void noteOn(int pitch, float velocity);
    void noteOff(int pitch);

    // Process audio
    void process(float* outL, float* outR, int numSamples, const SampleBuffer& buffer);

    // Reset all grains
    void reset();

private:
    double sampleRate;
    int maxGrains;
    std::vector<Grain> grains;

    // Grain scheduling
    float grainRate = 10.0f;       // Grains per second
    float grainSize = 100.0f;      // Duration in ms
    float samplesUntilNextGrain = 0.0f;

    // Position
    float position = 0.0f;         // Normalized 0-1
    float positionRandom = 0.0f;

    // Pitch
    float pitchSemitones = 0.0f;
    float pitchRandom = 0.0f;

    // Pan
    float pan = 0.0f;              // -1 to 1
    float panRandom = 0.0f;

    // Envelope
    float envAttack = 0.1f;
    float envRelease = 0.1f;

    // State
    bool playing = false;
    float velocity = 1.0f;
    int currentNote = -1;

    // Random generation
    std::mt19937 rng;
    std::uniform_real_distribution<float> dist{-1.0f, 1.0f};

    // Helper methods
    void triggerGrain();
    float semitoneToRatio(float semitones);
    int findFreeGrain();
};

} // namespace GrainEngine
