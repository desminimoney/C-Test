#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <vector>

class StratusAudioProcessor;

namespace stratus
{
/** Base for the small visualisers. refresh() is called from the editor's timer
    and should repaint only when something changed. */
class DisplayBase : public juce::Component
{
public:
    virtual void refresh() = 0;

protected:
    void paintFrame (juce::Graphics& g) const;
    void strokeAndFill (juce::Graphics& g, const juce::Path& line, float baselineY, bool enabled) const;
    float param (const juce::String& id) const;

    explicit DisplayBase (juce::AudioProcessorValueTreeState& s) : apvts (s) {}
    juce::AudioProcessorValueTreeState& apvts;
};

class WaveDisplay : public DisplayBase
{
public:
    WaveDisplay (StratusAudioProcessor& p, int oscIndex);
    void refresh() override;
    void paint (juce::Graphics&) override;

private:
    StratusAudioProcessor& proc;
    int osc;
    float lastKey = -1.0f;
};

class EnvelopeDisplay : public DisplayBase
{
public:
    EnvelopeDisplay (juce::AudioProcessorValueTreeState& s, juce::String prefix);
    void refresh() override;
    void paint (juce::Graphics&) override;

private:
    juce::String prefix;
    float lastKey = -1.0f;
};

class FilterDisplay : public DisplayBase
{
public:
    explicit FilterDisplay (juce::AudioProcessorValueTreeState& s) : DisplayBase (s) {}
    void refresh() override;
    void paint (juce::Graphics&) override;

private:
    float lastKey = -1.0f;
};

class LfoDisplay : public DisplayBase
{
public:
    LfoDisplay (juce::AudioProcessorValueTreeState& s, int lfoIndex);
    void refresh() override;
    void paint (juce::Graphics&) override;

private:
    int lfo;
    float lastKey = -1.0f;
};

class ScopeDisplay : public DisplayBase
{
public:
    explicit ScopeDisplay (StratusAudioProcessor& p);
    void refresh() override;
    void paint (juce::Graphics&) override;

private:
    StratusAudioProcessor& proc;
    std::vector<float> samples;
};
} // namespace stratus
