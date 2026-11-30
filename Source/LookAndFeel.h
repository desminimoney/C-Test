#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace stratus
{
struct Palette
{
    static inline const juce::Colour background  { 0xff0c0f15 };
    static inline const juce::Colour panel       { 0xff151922 };
    static inline const juce::Colour panelHeader { 0xff1b2029 };
    static inline const juce::Colour panelEdge   { 0xff262c3a };
    static inline const juce::Colour display     { 0xff0e1219 };
    static inline const juce::Colour text        { 0xffdce3ee };
    static inline const juce::Colour textDim     { 0xff7d8799 };
    static inline const juce::Colour accent      { 0xff5eead4 };
    static inline const juce::Colour accent2     { 0xffa78bfa };
    static inline const juce::Colour track       { 0xff2a3040 };
    static inline const juce::Colour knob        { 0xff1f242e };
};

class StratusLookAndFeel : public juce::LookAndFeel_V4
{
public:
    StratusLookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height, float sliderPos,
                           float rotaryStartAngle, float rotaryEndAngle, juce::Slider&) override;

    void drawComboBox (juce::Graphics&, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH, juce::ComboBox&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;

    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool highlighted, bool down) override;

    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool highlighted, bool down) override;
    juce::Font getTextButtonFont (juce::TextButton&, int buttonHeight) override;

    juce::Font getPopupMenuFont() override;
    juce::Label* createSliderTextBox (juce::Slider&) override;
};
} // namespace stratus
