#pragma once

#include <vector>
#include <memory>
#include <cstdint>
#include <cmath>

namespace GrainEngine {

// Holds loaded audio sample data for granular processing
class SampleBuffer {
public:
    SampleBuffer() = default;
    ~SampleBuffer() = default;

    // Load audio data (mono or stereo interleaved)
    void loadMono(const float* data, size_t numSamples, double sampleRate);
    void loadStereo(const float* dataL, const float* dataR, size_t numSamples, double sampleRate);

    // Clear all data
    void clear();

    // Query
    bool hasData() const { return !bufferL.empty(); }
    bool isStereo() const { return !bufferR.empty(); }
    size_t getNumSamples() const { return bufferL.size(); }
    double getSampleRate() const { return sampleRate; }
    double getDurationSeconds() const {
        return sampleRate > 0 ? bufferL.size() / sampleRate : 0.0;
    }

    // Get sample with linear interpolation
    // position is normalized (0-1)
    void getSampleInterpolated(float position, float& outL, float& outR) const;

    // Get sample at exact index
    void getSample(size_t index, float& outL, float& outR) const;

    // Convert normalized position to sample index
    size_t positionToIndex(float normalizedPos) const {
        return static_cast<size_t>(normalizedPos * (bufferL.size() - 1));
    }

private:
    std::vector<float> bufferL;
    std::vector<float> bufferR;
    double sampleRate = 44100.0;
};

} // namespace GrainEngine
