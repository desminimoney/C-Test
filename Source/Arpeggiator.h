#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <vector>
#include "Parameters.h"

namespace stratus
{
struct ArpSettings
{
    int mode = ArpMode::Up;
    int rate = ArpRate::Sixteenth;
    int octaves = 1;
    float gate = 0.6f;
};

/** Turns held notes into a tempo-synced, sample-accurate note pattern. */
class Arpeggiator
{
public:
    void prepare (double sampleRate);
    void reset();
    void process (juce::MidiBuffer& midi, int numSamples, double bpm, const ArpSettings& settings);

private:
    struct HeldNote { int note; float velocity; };

    int nextNote (const ArpSettings& s, float& velocity);
    void advance (double samples) noexcept;

    double sampleRate = 44100.0;
    std::vector<HeldNote> held, pattern;
    juce::MidiBuffer output;
    juce::Random rng;

    bool running = false;
    int currentNote = -1;
    int stepIndex = 0;
    double samplesToNextStep = 0.0;
    double samplesToNoteOff = -1.0;
};
} // namespace stratus
