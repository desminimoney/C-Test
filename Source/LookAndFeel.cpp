#include "LookAndFeel.h"

namespace stratus
{
using namespace juce;

StratusLookAndFeel::StratusLookAndFeel()
{
    setColour (ResizableWindow::backgroundColourId, Palette::background);
    setColour (Label::textColourId, Palette::text);

    setColour (Slider::textBoxTextColourId, Palette::textDim);
    setColour (Slider::textBoxBackgroundColourId, Colours::transparentBlack);
    setColour (Slider::textBoxOutlineColourId, Colours::transparentBlack);
    setColour (Slider::textBoxHighlightColourId, Palette::accent.withAlpha (0.3f));

    setColour (ComboBox::backgroundColourId, Palette::display);
    setColour (ComboBox::textColourId, Palette::text);
    setColour (ComboBox::outlineColourId, Palette::panelEdge);
    setColour (ComboBox::arrowColourId, Palette::accent);

    setColour (PopupMenu::backgroundColourId, Palette::panel);
    setColour (PopupMenu::textColourId, Palette::text);
    setColour (PopupMenu::headerTextColourId, Palette::accent);
    setColour (PopupMenu::highlightedBackgroundColourId, Palette::accent.withAlpha (0.25f));
    setColour (PopupMenu::highlightedTextColourId, Colours::white);

    setColour (TextButton::buttonColourId, Palette::panelHeader);
    setColour (TextButton::buttonOnColourId, Palette::accent.withAlpha (0.2f));
    setColour (TextButton::textColourOffId, Palette::textDim);
    setColour (TextButton::textColourOnId, Palette::accent);

    setColour (TextEditor::backgroundColourId, Palette::display);
    setColour (TextEditor::textColourId, Palette::text);
    setColour (TextEditor::outlineColourId, Palette::panelEdge);
    setColour (TextEditor::focusedOutlineColourId, Palette::accent);

    setColour (AlertWindow::backgroundColourId, Palette::panel);
    setColour (AlertWindow::textColourId, Palette::text);
    setColour (AlertWindow::outlineColourId, Palette::panelEdge);
}

void StratusLookAndFeel::drawRotarySlider (Graphics& g, int x, int y, int width, int height, float sliderPos,
                                           float startAngle, float endAngle, Slider& slider)
{
    const auto bounds = Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (2.0f);
    const float radius = jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const float cx = bounds.getCentreX(), cy = bounds.getCentreY();
    const float lineW = 3.5f;
    const float arcR = radius - lineW * 0.5f;
    const bool enabled = slider.isEnabled();

    Path track;
    track.addCentredArc (cx, cy, arcR, arcR, 0.0f, startAngle, endAngle, true);
    g.setColour (Palette::track);
    g.strokePath (track, PathStrokeType (lineW, PathStrokeType::curved, PathStrokeType::rounded));

    const bool bipolar = (bool) slider.getProperties().getWithDefault ("bipolar", false);
    const float angle = startAngle + sliderPos * (endAngle - startAngle);
    const float from = bipolar ? (startAngle + endAngle) * 0.5f : startAngle;

    if (std::abs (angle - from) > 0.001f)
    {
        Path value;
        value.addCentredArc (cx, cy, arcR, arcR, 0.0f, jmin (from, angle), jmax (from, angle), true);
        ColourGradient grad (Palette::accent, cx - radius, cy + radius, Palette::accent2, cx + radius, cy - radius, false);
        g.setGradientFill (grad);
        g.setOpacity (enabled ? 1.0f : 0.4f);
        g.strokePath (value, PathStrokeType (lineW, PathStrokeType::curved, PathStrokeType::rounded));
        g.setOpacity (1.0f);
    }

    const float bodyR = arcR - 6.0f;
    if (bodyR > 2.0f)
    {
        g.setGradientFill (ColourGradient (Palette::knob.brighter (0.15f), cx, cy - bodyR, Palette::knob.darker (0.3f), cx, cy + bodyR, false));
        g.fillEllipse (cx - bodyR, cy - bodyR, bodyR * 2.0f, bodyR * 2.0f);
        g.setColour (Palette::panelEdge);
        g.drawEllipse (cx - bodyR, cy - bodyR, bodyR * 2.0f, bodyR * 2.0f, 1.0f);

        const float r1 = bodyR * 0.35f, r2 = bodyR * 0.9f;
        g.setColour (enabled ? Palette::text : Palette::textDim);
        g.drawLine (cx + r1 * std::sin (angle), cy - r1 * std::cos (angle),
                    cx + r2 * std::sin (angle), cy - r2 * std::cos (angle), 2.0f);
    }
}

void StratusLookAndFeel::drawComboBox (Graphics& g, int width, int height, bool, int, int, int, int, ComboBox& box)
{
    const auto b = Rectangle<float> (0.0f, 0.0f, (float) width, (float) height).reduced (0.5f);
    g.setColour (box.findColour (ComboBox::backgroundColourId));
    g.fillRoundedRectangle (b, 4.0f);
    g.setColour (box.hasKeyboardFocus (true) ? Palette::accent.withAlpha (0.6f) : box.findColour (ComboBox::outlineColourId));
    g.drawRoundedRectangle (b, 4.0f, 1.0f);

    Path arrow;
    const float ax = (float) width - 14.0f, ay = (float) height * 0.5f;
    arrow.startNewSubPath (ax - 4.0f, ay - 2.0f);
    arrow.lineTo (ax, ay + 2.5f);
    arrow.lineTo (ax + 4.0f, ay - 2.0f);
    g.setColour (box.findColour (ComboBox::arrowColourId));
    g.strokePath (arrow, PathStrokeType (1.6f, PathStrokeType::curved, PathStrokeType::rounded));
}

Font StratusLookAndFeel::getComboBoxFont (ComboBox&)
{
    return Font (FontOptions (13.0f));
}

void StratusLookAndFeel::positionComboBoxText (ComboBox& box, Label& label)
{
    label.setBounds (6, 1, box.getWidth() - 26, box.getHeight() - 2);
    label.setFont (getComboBoxFont (box));
}

void StratusLookAndFeel::drawToggleButton (Graphics& g, ToggleButton& button, bool highlighted, bool)
{
    const auto b = button.getLocalBounds().toFloat();
    const float pillW = 30.0f, pillH = 15.0f;
    const bool hasText = button.getButtonText().isNotEmpty();
    Rectangle<float> pill (hasText ? b.getX() + 2.0f : b.getCentreX() - pillW * 0.5f, b.getCentreY() - pillH * 0.5f, pillW, pillH);

    const bool isOn = button.getToggleState();
    g.setColour (isOn ? Palette::accent.withAlpha (highlighted ? 1.0f : 0.85f) : Palette::track.brighter (highlighted ? 0.2f : 0.0f));
    g.fillRoundedRectangle (pill, pillH * 0.5f);

    const float d = pillH - 4.0f;
    const float knobX = isOn ? pill.getRight() - 2.0f - d : pill.getX() + 2.0f;
    g.setColour (isOn ? Palette::background : Palette::textDim);
    g.fillEllipse (knobX, pill.getY() + 2.0f, d, d);

    if (hasText)
    {
        g.setColour (Palette::text);
        g.setFont (Font (FontOptions (12.0f)));
        g.drawText (button.getButtonText(), Rectangle<float> (pill.getRight() + 6.0f, 0.0f, b.getWidth() - pill.getRight() - 6.0f, b.getHeight()),
                    Justification::centredLeft);
    }
}

void StratusLookAndFeel::drawButtonBackground (Graphics& g, Button& button, const Colour&, bool highlighted, bool down)
{
    const auto b = button.getLocalBounds().toFloat().reduced (0.5f);
    const bool isOn = button.getToggleState();

    auto fill = isOn ? Palette::accent.withAlpha (0.16f) : Palette::panelHeader;
    if (highlighted) fill = fill.brighter (0.15f);
    if (down) fill = fill.darker (0.2f);

    g.setColour (fill);
    g.fillRoundedRectangle (b, 5.0f);
    g.setColour (isOn ? Palette::accent.withAlpha (0.7f) : Palette::panelEdge);
    g.drawRoundedRectangle (b, 5.0f, 1.0f);
}

Font StratusLookAndFeel::getTextButtonFont (TextButton&, int)
{
    return Font (FontOptions (13.0f).withStyle ("Bold"));
}

Font StratusLookAndFeel::getPopupMenuFont()
{
    return Font (FontOptions (14.0f));
}

Label* StratusLookAndFeel::createSliderTextBox (Slider& slider)
{
    auto* l = LookAndFeel_V4::createSliderTextBox (slider);
    l->setFont (Font (FontOptions (11.0f)));
    l->setColour (Label::outlineColourId, Colours::transparentBlack);
    l->setColour (Label::backgroundColourId, Colours::transparentBlack);
    l->setColour (Label::textColourId, Palette::textDim);
    return l;
}
} // namespace stratus
