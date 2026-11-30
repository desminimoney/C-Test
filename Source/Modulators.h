#pragma once

#include <juce_core/juce_core.h>
#include <cmath>
#include "Parameters.h"

namespace stratus
{
/** Global LFO producing a bipolar (-1..1) control signal, free running or tempo synced. */
class LFO
{
public:
    void prepare (double sr) { sampleRate = sr; reset(); }

    void reset()
    {
        phase = 0.0;
        prev = 0.0f;
        next = held = rng.nextFloat() * 2.0f - 1.0f;
    }

    void process (float* out, int numSamples, int shape, float rateHz, bool sync, int division,
                  double bpm, bool playing, double ppq)
    {
        const double beats = divisionBeats (division);
        const double freq = sync ? (bpm / 60.0) / beats : (double) rateHz;

        // Lock to the host timeline while it's playing.
        if (sync && playing)
        {
            double ph = std::fmod (ppq / beats, 1.0);
            if (ph < 0.0) ph += 1.0;
            if (ph < phase - 0.5)
                newCycle();
            phase = ph;
        }

        const double inc = freq / sampleRate;
        for (int i = 0; i < numSamples; ++i)
        {
            out[i] = value (shape);
            phase += inc;
            if (phase >= 1.0)
            {
                phase -= 1.0;
                newCycle();
            }
        }
    }

private:
    void newCycle()
    {
        prev = next;
        next = rng.nextFloat() * 2.0f - 1.0f;
        held = next;
    }

    float value (int shape) const noexcept
    {
        const float p = (float) phase;
        switch (shape)
        {
            case LfoShape::Triangle:     return p < 0.5f ? 4.0f * p - 1.0f : 3.0f - 4.0f * p;
            case LfoShape::SawUp:        return 2.0f * p - 1.0f;
            case LfoShape::SawDown:      return 1.0f - 2.0f * p;
            case LfoShape::Square:       return p < 0.5f ? 1.0f : -1.0f;
            case LfoShape::SampleHold:   return held;
            case LfoShape::SmoothRandom: return prev + (next - prev) * (0.5f - 0.5f * std::cos (juce::MathConstants<float>::pi * p));
            case LfoShape::Sine:
            default:                     return std::sin (juce::MathConstants<float>::twoPi * p);
        }
    }

    double sampleRate = 44100.0, phase = 0.0;
    float prev = 0.0f, next = 0.0f, held = 0.0f;
    juce::Random rng;
};
} // namespace stratus
