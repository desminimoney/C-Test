#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"
#include "LookAndFeel.h"
#include "Displays.h"

namespace stratus
{
/** Rounded section with a title bar that flows its items left-to-right. */
class Panel : public juce::Component
{
public:
    explicit Panel (juce::String titleText) : title (std::move (titleText)) {}

    void addItem (juce::Component* c, int width, int height);   // width < 0 = full row
    void setPowerButton (juce::Component* c);
    void paint (juce::Graphics&) override;
    void resized() override;

    static constexpr int headerHeight = 26, padding = 10, gap = 6;

private:
    struct Item { juce::Component* comp; int w, h; };
    std::vector<Item> items;
    juce::Component* power = nullptr;
    juce::String title;
};

class Knob : public juce::Component
{
public:
    Knob (const juce::String& labelText, bool bipolar);
    void resized() override;
    juce::Label label;
    juce::Slider slider;
};

class LabeledCombo : public juce::Component
{
public:
    explicit LabeledCombo (const juce::String& labelText);
    void resized() override;
    juce::Label label;
    juce::ComboBox box;
};

class LabeledToggle : public juce::Component
{
public:
    explicit LabeledToggle (const juce::String& labelText);
    void resized() override;
    juce::Label label;
    juce::ToggleButton button;
};

class Background : public juce::Component
{
public:
    void paint (juce::Graphics&) override;
};
} // namespace stratus

class StratusAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit StratusAudioProcessorEditor (StratusAudioProcessor&);
    ~StratusAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    static constexpr int baseWidth = 1040, baseHeight = 720;
    static constexpr int knobW = 58, knobH = 76, comboH = 44;

    void timerCallback() override;

    stratus::Panel& makePanel (int page, const juce::String& title, juce::Rectangle<int> bounds, const juce::String& powerParam = {});
    void addKnob (stratus::Panel&, const juce::String& id, const juce::String& label, bool bipolar = false);
    void addCombo (stratus::Panel&, const juce::String& id, const juce::String& label, int width = 120);
    void addToggle (stratus::Panel&, const juce::String& id, const juce::String& label);
    void addDisplay (stratus::Panel&, std::unique_ptr<stratus::DisplayBase> display, int height);
    void addSpacer (stratus::Panel&, int width, int height);
    void addText (stratus::Panel&, const juce::String& text, int width, int height);

    void buildSynthPage();
    void buildModPage();
    void buildFxPage();
    void showPage (int index);

    void rebuildPresetList();
    void stepPreset (int delta);
    void loadPresetEntry (int entryIndex);
    void savePresetDialog();

    StratusAudioProcessor& proc;
    stratus::StratusLookAndFeel lnf;

    stratus::Background content;
    std::array<juce::Component, 3> pages;
    std::array<juce::TextButton, 3> tabs;
    juce::ComboBox presetBox;
    juce::TextButton prevButton { "<" }, nextButton { ">" }, saveButton { "SAVE" };
    juce::Slider masterSlider;
    juce::Label masterLabel, voicesLabel;
    juce::MidiKeyboardComponent keyboard;

    std::vector<std::unique_ptr<juce::Component>> owned;
    std::vector<std::unique_ptr<stratus::Panel>> panels;
    std::vector<std::pair<int, stratus::DisplayBase*>> displays;   // page index, display

    std::vector<std::unique_ptr<SliderAttachment>> sliderAttachments;
    std::vector<std::unique_ptr<ComboAttachment>> comboAttachments;
    std::vector<std::unique_ptr<ButtonAttachment>> buttonAttachments;

    struct PresetEntry { bool isUser; int index; juce::String name; int itemId; };
    std::vector<PresetEntry> presetEntries;
    juce::String shownPresetName;
    int shownFactoryIndex = -2;
    int currentPage = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StratusAudioProcessorEditor)
};
