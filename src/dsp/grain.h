#pragma once

#include "envelope.h"
#include "sample_buffer.h"

namespace GrainEngine {

// A single grain of audio
class Grain {
public:
    Grain() = default;

    void setSampleRate(double sr) {
        sampleRate = sr;
        envelope.setSampleRate(sr);
    }

    // Initialize and start the grain
    // position: normalized position in sample (0-1)
    // durationMs: grain length in milliseconds
    // pitchRatio: playback speed (1.0 = normal, 2.0 = octave up, 0.5 = octave down)
    // pan: stereo position (-1 to 1)
    // amplitude: gain (0-1)
    void trigger(float position, float durationMs, float pitchRatio,
                 float pan, float amplitude);

    // Process one sample, returns true if grain is still active
    bool process(float& outL, float& outR, const SampleBuffer& buffer);

    // State
    bool isActive() const { return active; }
    void kill() { active = false; }

    // Set envelope shape
    void setEnvelope(float attack, float release) {
        envelope.setAttack(attack);
        envelope.setRelease(release);
    }

private:
    double sampleRate = 44100.0;
    Envelope envelope;

    // Grain parameters
    float startPosition = 0.0f;   // Starting position in buffer (normalized)
    float currentPosition = 0.0f; // Current playback position (normalized)
    float pitchRatio = 1.0f;      // Playback rate
    float panL = 1.0f;            // Left pan coefficient
    float panR = 1.0f;            // Right pan coefficient
    float amplitude = 1.0f;

    int grainSamples = 0;         // Total grain duration in samples
    int samplesProcessed = 0;

    bool active = false;
};

} // namespace GrainEngine
