#pragma once

#include <vector>
#include "Voice.h"

namespace stratus
{
/** Voice allocation: poly with voice stealing, mono and legato with a note
    stack, sustain pedal, pitch bend, mod wheel and aftertouch. */
class SynthEngine
{
public:
    void prepare (double sampleRate);
    void handleMidi (const juce::MidiMessage& m, const SynthParams& p);
    void render (float* outL, float* outR, int startSample, int numSamples, RenderContext& ctx) noexcept;

    void releaseAll() noexcept;
    void killAll() noexcept;
    int getActiveVoiceCount() const noexcept;

private:
    void noteOn (int note, float velocity, const SynthParams& p);
    void noteOff (int note, const SynthParams& p);
    void setSustain (bool down) noexcept;
    float glideStart (int note, const SynthParams& p) const noexcept;

    std::array<Voice, maxVoices> voices;
    std::vector<int> monoStack;
    bool sustainDown = false;
    juce::uint32 ageCounter = 0;
    float lastPitch = -1.0f, lastVelocity = 1.0f;
    float modWheel = 0.0f, aftertouch = 0.0f, pitchBend = 0.0f;
    int lastMode = -1;
};
} // namespace stratus
