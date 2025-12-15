#pragma once

#include <cmath>

namespace GrainEngine {

// Simple grain envelope generator
class Envelope {
public:
    Envelope() = default;

    void setSampleRate(double sr) { sampleRate = sr; }

    // Set envelope times as proportion of grain duration (0-1)
    void setAttack(float attackProportion) { attack = attackProportion; }
    void setRelease(float releaseProportion) { release = releaseProportion; }

    // Initialize for a grain with given duration in samples
    void trigger(int grainDurationSamples) {
        totalSamples = grainDurationSamples;
        attackSamples = static_cast<int>(attack * totalSamples);
        releaseSamples = static_cast<int>(release * totalSamples);

        // Ensure attack + release don't exceed total
        if (attackSamples + releaseSamples > totalSamples) {
            float ratio = static_cast<float>(totalSamples) / (attackSamples + releaseSamples);
            attackSamples = static_cast<int>(attackSamples * ratio);
            releaseSamples = static_cast<int>(releaseSamples * ratio);
        }

        sustainStart = attackSamples;
        releaseStart = totalSamples - releaseSamples;
        position = 0;
        active = true;
    }

    // Get next envelope value and advance position
    float process() {
        if (!active || position >= totalSamples) {
            active = false;
            return 0.0f;
        }

        float value = 1.0f;

        if (position < attackSamples && attackSamples > 0) {
            // Attack phase - linear ramp up
            value = static_cast<float>(position) / attackSamples;
        } else if (position >= releaseStart && releaseSamples > 0) {
            // Release phase - linear ramp down
            int releasePos = position - releaseStart;
            value = 1.0f - static_cast<float>(releasePos) / releaseSamples;
        }
        // Sustain phase = 1.0

        position++;
        if (position >= totalSamples) {
            active = false;
        }

        return value;
    }

    bool isActive() const { return active; }
    void reset() {
        position = 0;
        active = false;
    }

private:
    double sampleRate = 44100.0;
    float attack = 0.1f;    // Proportion of grain for attack
    float release = 0.1f;   // Proportion of grain for release

    int totalSamples = 0;
    int attackSamples = 0;
    int releaseSamples = 0;
    int sustainStart = 0;
    int releaseStart = 0;
    int position = 0;
    bool active = false;
};

} // namespace GrainEngine
