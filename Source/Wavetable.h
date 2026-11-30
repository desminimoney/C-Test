#pragma once

#include <juce_dsp/juce_dsp.h>
#include <vector>
#include "Parameters.h"

namespace stratus
{
/** A bank of band-limited wavetables. Each waveform is stored as a set of
    "mip levels", one per octave, each containing only the harmonics that fit
    below Nyquist for the notes it serves, so the oscillators don't alias. */
class WavetableBank
{
public:
    static constexpr int tableSize = 2048;
    static constexpr int numLevels = 11;
    static constexpr int numWaves  = Wave::Count;

    void build (double sampleRate);
    bool isBuiltFor (double sampleRate) const noexcept { return built && sampleRate == builtRate; }

    int levelForFrequency (float hz) const noexcept;

    const float* table (int wave, int level) const noexcept
    {
        return data.data() + (size_t) (wave * numLevels + level) * (size_t) (tableSize + 1);
    }

    /** wavePos: 0..numWaves-1 (fraction morphs into the next wave). phase: 0..1. */
    inline float read (float wavePos, int level, float phase) const noexcept
    {
        const int w0 = (int) wavePos;
        const float wf = wavePos - (float) w0;
        const float idx = phase * (float) tableSize;
        const int i0 = (int) idx;
        const float f = idx - (float) i0;

        const float* t0 = table (w0, level);
        const float s0 = t0[i0] + f * (t0[i0 + 1] - t0[i0]);

        if (wf > 0.0001f && w0 + 1 < numWaves)
        {
            const float* t1 = table (w0 + 1, level);
            const float s1 = t1[i0] + f * (t1[i0 + 1] - t1[i0]);
            return s0 + wf * (s1 - s0);
        }
        return s0;
    }

private:
    std::vector<float> data;
    bool built = false;
    double builtRate = 0.0;
};
} // namespace stratus
