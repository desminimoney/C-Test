#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <vector>

namespace stratus
{
struct FactoryPreset
{
    juce::String name, category;
    std::vector<std::pair<juce::String, float>> values;   // parameter id -> real (unnormalised) value
};

const std::vector<FactoryPreset>& getFactoryPresets();

class PresetManager
{
public:
    explicit PresetManager (juce::AudioProcessorValueTreeState& state) : apvts (state) {}

    void loadFactory (int index);
    bool saveUser (const juce::String& name);
    bool loadUser (const juce::String& name);
    juce::StringArray getUserPresetNames() const;
    static juce::File getUserPresetFolder();

    juce::String getCurrentName() const;
    void syncIndexFromName();   // after a host restores state
    int getCurrentFactoryIndex() const noexcept { return currentFactory; }

private:
    void resetToDefaults();
    void setCurrentName (const juce::String& name);

    juce::AudioProcessorValueTreeState& apvts;
    int currentFactory = 0;
};
} // namespace stratus
