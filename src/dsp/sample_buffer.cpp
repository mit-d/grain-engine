#include "sample_buffer.h"

namespace GrainEngine {

void SampleBuffer::loadMono(const float* data, size_t numSamples, double sr) {
    sampleRate = sr;
    bufferL.assign(data, data + numSamples);
    bufferR.clear();  // Mono - no right channel
}

void SampleBuffer::loadStereo(const float* dataL, const float* dataR,
                               size_t numSamples, double sr) {
    sampleRate = sr;
    bufferL.assign(dataL, dataL + numSamples);
    bufferR.assign(dataR, dataR + numSamples);
}

void SampleBuffer::clear() {
    bufferL.clear();
    bufferR.clear();
}

void SampleBuffer::getSampleInterpolated(float position, float& outL, float& outR) const {
    if (bufferL.empty()) {
        outL = outR = 0.0f;
        return;
    }

    // Clamp position
    position = std::max(0.0f, std::min(1.0f, position));

    // Convert to sample position
    float samplePos = position * (bufferL.size() - 1);
    size_t index0 = static_cast<size_t>(samplePos);
    size_t index1 = std::min(index0 + 1, bufferL.size() - 1);
    float frac = samplePos - index0;

    // Linear interpolation
    outL = bufferL[index0] * (1.0f - frac) + bufferL[index1] * frac;

    if (!bufferR.empty()) {
        outR = bufferR[index0] * (1.0f - frac) + bufferR[index1] * frac;
    } else {
        outR = outL;  // Mono to stereo
    }
}

void SampleBuffer::getSample(size_t index, float& outL, float& outR) const {
    if (bufferL.empty() || index >= bufferL.size()) {
        outL = outR = 0.0f;
        return;
    }

    outL = bufferL[index];
    outR = bufferR.empty() ? outL : bufferR[index];
}

} // namespace GrainEngine
