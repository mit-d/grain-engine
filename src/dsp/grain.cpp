#include "grain.h"
#include <cmath>

namespace GrainEngine {

void Grain::trigger(float position, float durationMs, float pitchRatio_, float pan,
                    float amplitude_) {
    startPosition = position;
    currentPosition = position;
    pitchRatio = pitchRatio_;
    amplitude = amplitude_;

    // Calculate pan coefficients (constant power panning)
    float panNorm = (pan + 1.0f) * 0.5f;   // Convert -1..1 to 0..1
    panL = std::cos(panNorm * 1.5707963f); // pi/2
    panR = std::sin(panNorm * 1.5707963f);

    // Calculate grain duration in samples
    grainSamples = static_cast<int>((durationMs / 1000.0) * sampleRate);
    samplesProcessed = 0;

    // Start envelope
    envelope.trigger(grainSamples);

    active = true;
}

bool Grain::process(float& outL, float& outR, const SampleBuffer& buffer) {
    if (!active || !buffer.hasData()) {
        outL = outR = 0.0f;
        return false;
    }

    // Get envelope value
    float envValue = envelope.process();
    if (!envelope.isActive()) {
        active = false;
        outL = outR = 0.0f;
        return false;
    }

    // Get interpolated sample from buffer
    float sampleL, sampleR;
    buffer.getSampleInterpolated(currentPosition, sampleL, sampleR);

    // Apply envelope and amplitude
    float gain = envValue * amplitude;
    sampleL *= gain;
    sampleR *= gain;

    // Apply panning
    outL = sampleL * panL;
    outR = sampleR * panR;

    // Advance position based on pitch ratio
    // pitchRatio > 1 = faster playback (higher pitch)
    // pitchRatio < 1 = slower playback (lower pitch)
    float increment = pitchRatio / buffer.getNumSamples();
    currentPosition += increment;

    // Wrap or clamp position
    if (currentPosition >= 1.0f || currentPosition < 0.0f) {
        // Option 1: Wrap around
        // currentPosition = fmodf(currentPosition, 1.0f);
        // if (currentPosition < 0.0f) currentPosition += 1.0f;

        // Option 2: Clamp and end grain early
        active = false;
    }

    samplesProcessed++;
    if (samplesProcessed >= grainSamples) {
        active = false;
    }

    return active;
}

} // namespace GrainEngine
