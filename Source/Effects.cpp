#include "Effects.h"
#include "Parameters.h"
#include <cmath>

namespace stratus
{
void FxChain::prepare (double sr, int maxBlockSize)
{
    sampleRate = sr;
    const juce::dsp::ProcessSpec spec { sr, (juce::uint32) std::max (1, maxBlockSize), 2 };

    chorus.prepare (spec);
    chorus.setCentreDelay (7.0f);
    chorus.setFeedback (0.0f);

    reverb.prepare (spec);

    const size_t delaySize = (size_t) (sr * 4.0) + 2;
    delayL.assign (delaySize, 0.0f);
    delayR.assign (delaySize, 0.0f);
    delayTime.reset (sr, 0.12);
    delayTime.setCurrentAndTargetValue ((float) (sr * 0.375));

    reset();
}

void FxChain::reset()
{
    chorus.reset();
    reverb.reset();
    std::fill (delayL.begin(), delayL.end(), 0.0f);
    std::fill (delayR.begin(), delayR.end(), 0.0f);
    delayWrite = 0;
    dampL = dampR = 0.0f;
}

void FxChain::process (juce::AudioBuffer<float>& buffer, const FxParams& p, double bpm)
{
    if (buffer.getNumChannels() < 2)
        return;

    const int n = buffer.getNumSamples();
    float* L = buffer.getWritePointer (0);
    float* R = buffer.getWritePointer (1);

    // Distortion
    if (p.distOn)
    {
        const float g = 1.0f + p.distDrive * 24.0f;
        const float makeup = 1.0f / std::sqrt (g);
        for (int i = 0; i < n; ++i)
        {
            L[i] += (std::tanh (L[i] * g) * makeup - L[i]) * p.distMix;
            R[i] += (std::tanh (R[i] * g) * makeup - R[i]) * p.distMix;
        }
    }

    juce::dsp::AudioBlock<float> block (buffer.getArrayOfWritePointers(), 2, (size_t) n);
    juce::dsp::ProcessContextReplacing<float> context (block);

    // Chorus
    if (p.chorusOn)
    {
        if (! chorusWasOn)
            chorus.reset();
        chorus.setRate (p.chorusRate);
        chorus.setDepth (p.chorusDepth);
        chorus.setMix (p.chorusMix);
        chorus.process (context);
    }
    chorusWasOn = p.chorusOn;

    // Delay
    if (p.delayOn)
    {
        if (! delayWasOn)
        {
            std::fill (delayL.begin(), delayL.end(), 0.0f);
            std::fill (delayR.begin(), delayR.end(), 0.0f);
            dampL = dampR = 0.0f;
        }
        processDelay (L, R, n, p, bpm);
    }
    delayWasOn = p.delayOn;

    // Reverb
    if (p.reverbOn)
    {
        if (! reverbWasOn)
            reverb.reset();

        juce::dsp::Reverb::Parameters rp;
        const float halfPi = juce::MathConstants<float>::halfPi;
        rp.roomSize = p.reverbSize;
        rp.damping = p.reverbDamp;
        rp.width = p.reverbWidth;
        rp.wetLevel = 0.45f * std::sin (p.reverbMix * halfPi);
        rp.dryLevel = 0.5f * std::cos (p.reverbMix * halfPi);
        rp.freezeMode = 0.0f;

        if (rp.roomSize != lastReverbParams.roomSize || rp.damping != lastReverbParams.damping
            || rp.width != lastReverbParams.width || rp.wetLevel != lastReverbParams.wetLevel
            || rp.dryLevel != lastReverbParams.dryLevel)
        {
            reverb.setParameters (rp);
            lastReverbParams = rp;
        }
        reverb.process (context);
    }
    reverbWasOn = p.reverbOn;
}

void FxChain::processDelay (float* L, float* R, int numSamples, const FxParams& p, double bpm)
{
    const int size = (int) delayL.size();
    if (size < 4)
        return;

    const double seconds = std::min (divisionBeats (p.delayDiv) * 60.0 / std::max (bpm, 20.0), 3.9);
    delayTime.setTargetValue ((float) (seconds * sampleRate));

    const float fb = juce::jlimit (0.0f, 0.95f, p.delayFeedback);
    const float mix = p.delayMix;
    constexpr float damp = 0.5f;

    for (int i = 0; i < numSamples; ++i)
    {
        const float d = delayTime.getNextValue();
        float readPos = (float) delayWrite - d;
        while (readPos < 0.0f)
            readPos += (float) size;

        const int i0 = (int) readPos % size;
        const int i1 = (i0 + 1) % size;
        const float frac = readPos - std::floor (readPos);

        const float dl = delayL[(size_t) i0] + frac * (delayL[(size_t) i1] - delayL[(size_t) i0]);
        const float dr = delayR[(size_t) i0] + frac * (delayR[(size_t) i1] - delayR[(size_t) i0]);

        dampL += damp * (dl - dampL);
        dampR += damp * (dr - dampR);

        const float inL = L[i], inR = R[i];
        if (p.delayPing)
        {
            delayL[(size_t) delayWrite] = (inL + inR) * 0.5f + dampR * fb;
            delayR[(size_t) delayWrite] = dampL * fb;
        }
        else
        {
            delayL[(size_t) delayWrite] = inL + dampL * fb;
            delayR[(size_t) delayWrite] = inR + dampR * fb;
        }

        L[i] = inL + dl * mix;
        R[i] = inR + dr * mix;

        if (++delayWrite >= size)
            delayWrite = 0;
    }
}
} // namespace stratus
