#include "grain_cloud.h"
#include <cmath>
#include <algorithm>

namespace GrainEngine {

GrainCloud::GrainCloud(double sr, int maxGrains_)
    : sampleRate(sr)
    , maxGrains(maxGrains_)
    , grains(maxGrains_)
    , rng(std::random_device{}())
{
    for (auto& grain : grains) {
        grain.setSampleRate(sr);
    }
}

void GrainCloud::setGrainRate(float grainsPerSecond) {
    grainRate = std::max(0.1f, grainsPerSecond);
}

void GrainCloud::setGrainSize(float sizeMs) {
    grainSize = std::max(1.0f, sizeMs);
}

void GrainCloud::setPosition(float normalizedPosition) {
    position = std::clamp(normalizedPosition, 0.0f, 1.0f);
}

void GrainCloud::setPositionRandom(float amount) {
    positionRandom = std::clamp(amount, 0.0f, 1.0f);
}

void GrainCloud::setPitch(float semitones) {
    pitchSemitones = std::clamp(semitones, -48.0f, 48.0f);
}

void GrainCloud::setPitchRandom(float semitones) {
    pitchRandom = std::max(0.0f, semitones);
}

void GrainCloud::setPan(float p) {
    pan = std::clamp(p, -1.0f, 1.0f);
}

void GrainCloud::setPanRandom(float amount) {
    panRandom = std::clamp(amount, 0.0f, 1.0f);
}

void GrainCloud::setEnvelope(float attack, float release) {
    envAttack = std::clamp(attack, 0.0f, 0.5f);
    envRelease = std::clamp(release, 0.0f, 0.5f);
}

void GrainCloud::noteOn(int pitch, float vel) {
    currentNote = pitch;
    velocity = vel;
    playing = true;
    samplesUntilNextGrain = 0;  // Trigger immediately
}

void GrainCloud::noteOff(int pitch) {
    if (pitch == currentNote) {
        playing = false;
        currentNote = -1;
    }
}

void GrainCloud::process(float* outL, float* outR, int numSamples,
                          const SampleBuffer& buffer) {
    for (int i = 0; i < numSamples; ++i) {
        float sampleL = 0.0f;
        float sampleR = 0.0f;

        // Check if we need to spawn a new grain
        if (playing) {
            samplesUntilNextGrain -= 1.0f;
            if (samplesUntilNextGrain <= 0.0f) {
                triggerGrain();
                // Calculate samples until next grain
                float samplesPerGrain = sampleRate / grainRate;
                samplesUntilNextGrain = samplesPerGrain;
            }
        }

        // Process all active grains
        for (auto& grain : grains) {
            if (grain.isActive()) {
                float grainL, grainR;
                grain.process(grainL, grainR, buffer);
                sampleL += grainL;
                sampleR += grainR;
            }
        }

        outL[i] += sampleL;
        outR[i] += sampleR;
    }
}

void GrainCloud::triggerGrain() {
    int grainIndex = findFreeGrain();
    if (grainIndex < 0) return;  // No free grains

    Grain& grain = grains[grainIndex];

    // Calculate randomized parameters
    float pos = position + positionRandom * dist(rng) * 0.5f;
    pos = std::clamp(pos, 0.0f, 1.0f);

    float pitch = pitchSemitones + pitchRandom * dist(rng);
    float pitchRatio = semitoneToRatio(pitch);

    float grainPan = pan + panRandom * dist(rng);
    grainPan = std::clamp(grainPan, -1.0f, 1.0f);

    // Set envelope
    grain.setEnvelope(envAttack, envRelease);

    // Trigger the grain
    grain.trigger(pos, grainSize, pitchRatio, grainPan, velocity);
}

float GrainCloud::semitoneToRatio(float semitones) {
    // 12 semitones = 1 octave = 2x frequency
    return std::pow(2.0f, semitones / 12.0f);
}

int GrainCloud::findFreeGrain() {
    for (int i = 0; i < maxGrains; ++i) {
        if (!grains[i].isActive()) {
            return i;
        }
    }
    return -1;  // All grains in use
}

void GrainCloud::reset() {
    for (auto& grain : grains) {
        grain.kill();
    }
    playing = false;
    currentNote = -1;
    samplesUntilNextGrain = 0;
}

} // namespace GrainEngine
