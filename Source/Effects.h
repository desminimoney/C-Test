#pragma once

#include <juce_dsp/juce_dsp.h>
#include <vector>

namespace stratus
{
struct FxParams
{
    bool distOn = false;   float distDrive = 0.4f, distMix = 0.5f;
    bool chorusOn = false; float chorusRate = 0.6f, chorusDepth = 0.35f, chorusMix = 0.4f;
    bool delayOn = false;  int delayDiv = 7; float delayFeedback = 0.35f, delayMix = 0.25f; bool delayPing = true;
    bool reverbOn = false; float reverbSize = 0.7f, reverbDamp = 0.4f, reverbWidth = 1.0f, reverbMix = 0.3f;
};

/** Distortion -> Chorus -> Delay -> Reverb */
class FxChain
{
public:
    void prepare (double sampleRate, int maxBlockSize);
    void reset();
    void process (juce::AudioBuffer<float>& buffer, const FxParams& p, double bpm);

private:
    void processDelay (float* L, float* R, int numSamples, const FxParams& p, double bpm);

    double sampleRate = 44100.0;

    juce::dsp::Chorus<float> chorus;
    juce::dsp::Reverb reverb;
    juce::dsp::Reverb::Parameters lastReverbParams;

    std::vector<float> delayL, delayR;
    int delayWrite = 0;
    float dampL = 0.0f, dampR = 0.0f;
    juce::SmoothedValue<float> delayTime;

    bool chorusWasOn = false, delayWasOn = false, reverbWasOn = false;
};
} // namespace stratus
