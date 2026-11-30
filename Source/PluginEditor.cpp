#include "PluginEditor.h"

using namespace juce;
using namespace stratus;

//==============================================================================
namespace stratus
{
void Panel::addItem (Component* c, int width, int height)
{
    items.push_back ({ c, width, height });
    addAndMakeVisible (c);
}

void Panel::setPowerButton (Component* c)
{
    power = c;
    addAndMakeVisible (c);
}

void Panel::paint (Graphics& g)
{
    const auto b = getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (Palette::panel);
    g.fillRoundedRectangle (b, 8.0f);

    Path header;
    header.addRoundedRectangle (b.getX(), b.getY(), b.getWidth(), (float) headerHeight, 8.0f, 8.0f, true, true, false, false);
    g.setColour (Palette::panelHeader);
    g.fillPath (header);

    g.setColour (Palette::accent);
    g.fillRoundedRectangle (b.getX() + 10.0f, b.getY() + 9.0f, 3.0f, 8.0f, 1.5f);

    g.setColour (Palette::text);
    g.setFont (Font (FontOptions (12.0f).withStyle ("Bold")));
    g.drawText (title, Rectangle<float> (b.getX() + 20.0f, b.getY(), b.getWidth() - 70.0f, (float) headerHeight), Justification::centredLeft);

    g.setColour (Palette::panelEdge);
    g.drawRoundedRectangle (b, 8.0f, 1.0f);
}

void Panel::resized()
{
    const int innerW = getWidth() - 2 * padding;
    int y = headerHeight + gap;
    size_t i = 0;

    while (i < items.size())
    {
        size_t j = i;
        int rowW = 0, rowH = 0;
        while (j < items.size())
        {
            const int w = items[j].w < 0 ? innerW : items[j].w;
            const int newW = j == i ? w : rowW + gap + w;
            if (j > i && newW > innerW)
                break;
            rowW = newW;
            rowH = jmax (rowH, items[j].h);
            ++j;
            if (items[j - 1].w < 0)
                break;
        }

        int x = padding;
        for (size_t k = i; k < j; ++k)
        {
            const int w = items[k].w < 0 ? innerW : items[k].w;
            items[k].comp->setBounds (x, y + (rowH - items[k].h) / 2, w, items[k].h);
            x += w + gap;
        }

        y += rowH + gap;
        i = j;
    }

    if (power != nullptr)
        power->setBounds (getWidth() - padding - 36, 5, 36, 16);
}

Knob::Knob (const String& labelText, bool bipolar)
{
    label.setText (labelText, dontSendNotification);
    label.setJustificationType (Justification::centred);
    label.setFont (Font (FontOptions (11.5f)));
    label.setColour (Label::textColourId, Palette::textDim);
    label.setInterceptsMouseClicks (false, false);

    slider.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (Slider::TextBoxBelow, true, 64, 14);
    slider.getProperties().set ("bipolar", bipolar);
    slider.setColour (Slider::textBoxOutlineColourId, Colours::transparentBlack);
    slider.setColour (Slider::textBoxBackgroundColourId, Colours::transparentBlack);
    slider.setColour (Slider::textBoxTextColourId, Palette::textDim);

    addAndMakeVisible (label);
    addAndMakeVisible (slider);
}

void Knob::resized()
{
    auto b = getLocalBounds();
    label.setBounds (b.removeFromTop (14));
    slider.setBounds (b);
}

LabeledCombo::LabeledCombo (const String& labelText)
{
    label.setText (labelText, dontSendNotification);
    label.setFont (Font (FontOptions (11.5f)));
    label.setColour (Label::textColourId, Palette::textDim);
    addAndMakeVisible (label);
    addAndMakeVisible (box);
}

void LabeledCombo::resized()
{
    auto b = getLocalBounds();
    label.setBounds (b.removeFromTop (16));
    box.setBounds (b.removeFromBottom (24));
}

LabeledToggle::LabeledToggle (const String& labelText)
{
    label.setText (labelText, dontSendNotification);
    label.setJustificationType (Justification::centred);
    label.setFont (Font (FontOptions (11.5f)));
    label.setColour (Label::textColourId, Palette::textDim);
    addAndMakeVisible (label);
    addAndMakeVisible (button);
}

void LabeledToggle::resized()
{
    auto b = getLocalBounds();
    label.setBounds (b.removeFromTop (16));
    button.setBounds (b.removeFromBottom (24));
}

void Background::paint (Graphics& g)
{
    const auto b = getLocalBounds().toFloat();
    g.setGradientFill (ColourGradient (Palette::background.brighter (0.05f), 0.0f, 0.0f, Palette::background, 0.0f, b.getHeight(), false));
    g.fillAll();

    // Top bar
    g.setGradientFill (ColourGradient (Palette::panelHeader, 0.0f, 0.0f, Palette::background, 0.0f, 56.0f, false));
    g.fillRect (0.0f, 0.0f, b.getWidth(), 56.0f);
    g.setColour (Palette::panelEdge);
    g.drawHorizontalLine (56, 0.0f, b.getWidth());

    g.setGradientFill (ColourGradient (Palette::accent, 18.0f, 0.0f, Palette::accent2, 140.0f, 0.0f, false));
    g.setFont (Font (FontOptions (24.0f).withStyle ("Bold")));
    g.drawText ("STRATUS", Rectangle<float> (18.0f, 6.0f, 150.0f, 30.0f), Justification::centredLeft);
    g.setColour (Palette::textDim);
    g.setFont (Font (FontOptions (10.0f)));
    g.drawText ("HYBRID WAVETABLE SYNTH", Rectangle<float> (19.0f, 33.0f, 150.0f, 14.0f), Justification::centredLeft);
}
} // namespace stratus

//==============================================================================
StratusAudioProcessorEditor::StratusAudioProcessorEditor (StratusAudioProcessor& p)
    : AudioProcessorEditor (&p), proc (p),
      keyboard (p.keyboardState, MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel (&lnf);

    addAndMakeVisible (content);
    content.setBounds (0, 0, baseWidth, baseHeight);

    // Tabs
    const char* tabNames[] = { "SYNTH", "MODULATION", "ARP / FX" };
    for (int i = 0; i < 3; ++i)
    {
        auto& t = tabs[(size_t) i];
        t.setButtonText (tabNames[i]);
        t.setClickingTogglesState (false);
        t.onClick = [this, i] { showPage (i); };
        t.setBounds (180 + i * 104, 14, 98, 28);
        content.addAndMakeVisible (t);

        auto& page = pages[(size_t) i];
        page.setBounds (10, 62, 1020, 588);
        content.addChildComponent (page);
    }

    // Preset bar
    prevButton.onClick = [this] { stepPreset (-1); };
    nextButton.onClick = [this] { stepPreset (1); };
    saveButton.onClick = [this] { savePresetDialog(); };
    presetBox.setTextWhenNothingSelected ("Init");
    presetBox.onChange = [this]
    {
        const int id = presetBox.getSelectedId();
        for (int i = 0; i < (int) presetEntries.size(); ++i)
            if (presetEntries[(size_t) i].itemId == id)
                loadPresetEntry (i);
    };
    prevButton.setBounds (510, 14, 28, 28);
    presetBox.setBounds (542, 14, 250, 28);
    nextButton.setBounds (796, 14, 28, 28);
    saveButton.setBounds (830, 14, 56, 28);
    for (auto* c : std::initializer_list<Component*> { &prevButton, &presetBox, &nextButton, &saveButton })
        content.addAndMakeVisible (c);

    // Master volume + voice counter
    masterLabel.setText ("MASTER", dontSendNotification);
    masterLabel.setFont (Font (FontOptions (11.0f).withStyle ("Bold")));
    masterLabel.setColour (Label::textColourId, Palette::textDim);
    masterLabel.setJustificationType (Justification::centredRight);
    masterLabel.setBounds (900, 10, 70, 16);
    voicesLabel.setFont (Font (FontOptions (11.0f)));
    voicesLabel.setColour (Label::textColourId, Palette::textDim);
    voicesLabel.setJustificationType (Justification::centredRight);
    voicesLabel.setBounds (900, 28, 70, 16);
    masterSlider.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    masterSlider.setTextBoxStyle (Slider::NoTextBox, true, 0, 0);
    masterSlider.setPopupDisplayEnabled (true, true, this);
    masterSlider.setBounds (976, 6, 46, 46);
    sliderAttachments.push_back (std::make_unique<SliderAttachment> (proc.apvts, "master", masterSlider));
    content.addAndMakeVisible (masterLabel);
    content.addAndMakeVisible (voicesLabel);
    content.addAndMakeVisible (masterSlider);

    // On-screen keyboard
    keyboard.setAvailableRange (24, 108);
    keyboard.setLowestVisibleKey (36);
    keyboard.setKeyWidth (1040.0f / 36.0f);
    keyboard.setScrollButtonsVisible (true);
    keyboard.setWantsKeyboardFocus (false);
    keyboard.setColour (MidiKeyboardComponent::whiteNoteColourId, Colour (0xffd9dee7));
    keyboard.setColour (MidiKeyboardComponent::blackNoteColourId, Colour (0xff1a1e27));
    keyboard.setColour (MidiKeyboardComponent::keySeparatorLineColourId, Colour (0xff8a93a3));
    keyboard.setColour (MidiKeyboardComponent::keyDownOverlayColourId, Palette::accent.withAlpha (0.75f));
    keyboard.setColour (MidiKeyboardComponent::mouseOverKeyOverlayColourId, Palette::accent2.withAlpha (0.25f));
    keyboard.setColour (MidiKeyboardComponent::upDownButtonBackgroundColourId, Palette::panelHeader);
    keyboard.setColour (MidiKeyboardComponent::upDownButtonArrowColourId, Palette::accent);
    keyboard.setBounds (0, 656, baseWidth, 64);
    content.addAndMakeVisible (keyboard);

    buildSynthPage();
    buildModPage();
    buildFxPage();
    for (auto& panel : panels)
        panel->resized();

    rebuildPresetList();
    showPage (0);

    setResizable (true, true);
    setResizeLimits (baseWidth * 6 / 10, baseHeight * 6 / 10, baseWidth * 2, baseHeight * 2);
    if (auto* c = getConstrainer())
        c->setFixedAspectRatio ((double) baseWidth / (double) baseHeight);
    setSize (baseWidth, baseHeight);

    startTimerHz (30);
}

StratusAudioProcessorEditor::~StratusAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void StratusAudioProcessorEditor::paint (Graphics& g)
{
    g.fillAll (Palette::background);
}

void StratusAudioProcessorEditor::resized()
{
    const float scale = (float) getWidth() / (float) baseWidth;
    content.setTransform (AffineTransform::scale (scale));
}

//==============================================================================
Panel& StratusAudioProcessorEditor::makePanel (int page, const String& title, Rectangle<int> bounds, const String& powerParam)
{
    auto panel = std::make_unique<Panel> (title);
    pages[(size_t) page].addAndMakeVisible (*panel);
    panel->setBounds (bounds);

    if (powerParam.isNotEmpty())
    {
        auto toggle = std::make_unique<ToggleButton>();
        toggle->setTooltip ("On / Off");
        buttonAttachments.push_back (std::make_unique<ButtonAttachment> (proc.apvts, powerParam, *toggle));
        panel->setPowerButton (toggle.get());
        owned.push_back (std::move (toggle));
    }

    panels.push_back (std::move (panel));
    return *panels.back();
}

void StratusAudioProcessorEditor::addKnob (Panel& panel, const String& id, const String& label, bool bipolar)
{
    auto knob = std::make_unique<Knob> (label, bipolar);
    sliderAttachments.push_back (std::make_unique<SliderAttachment> (proc.apvts, id, knob->slider));
    if (auto* param = proc.apvts.getParameter (id))
        knob->slider.setDoubleClickReturnValue (true, (double) param->convertFrom0to1 (param->getDefaultValue()));
    panel.addItem (knob.get(), knobW, knobH);
    owned.push_back (std::move (knob));
}

void StratusAudioProcessorEditor::addCombo (Panel& panel, const String& id, const String& label, int width)
{
    auto combo = std::make_unique<LabeledCombo> (label);
    if (auto* choice = dynamic_cast<AudioParameterChoice*> (proc.apvts.getParameter (id)))
        combo->box.addItemList (choice->choices, 1);
    comboAttachments.push_back (std::make_unique<ComboAttachment> (proc.apvts, id, combo->box));
    panel.addItem (combo.get(), width, comboH);
    owned.push_back (std::move (combo));
}

void StratusAudioProcessorEditor::addToggle (Panel& panel, const String& id, const String& label)
{
    auto toggle = std::make_unique<LabeledToggle> (label);
    buttonAttachments.push_back (std::make_unique<ButtonAttachment> (proc.apvts, id, toggle->button));
    panel.addItem (toggle.get(), knobW, comboH);
    owned.push_back (std::move (toggle));
}

void StratusAudioProcessorEditor::addDisplay (Panel& panel, std::unique_ptr<DisplayBase> display, int height)
{
    int page = 0;
    for (int i = 0; i < 3; ++i)
        if (panel.getParentComponent() == &pages[(size_t) i])
            page = i;

    displays.push_back ({ page, display.get() });
    panel.addItem (display.get(), -1, height);
    owned.push_back (std::move (display));
}

void StratusAudioProcessorEditor::addSpacer (Panel& panel, int width, int height)
{
    auto spacer = std::make_unique<Component>();
    spacer->setInterceptsMouseClicks (false, false);
    panel.addItem (spacer.get(), width, height);
    owned.push_back (std::move (spacer));
}

void StratusAudioProcessorEditor::addText (Panel& panel, const String& text, int width, int height)
{
    auto label = std::make_unique<Label>();
    label->setText (text, dontSendNotification);
    label->setFont (Font (FontOptions (15.0f).withStyle ("Bold")));
    label->setColour (Label::textColourId, Palette::accent2);
    label->setJustificationType (Justification::centred);
    panel.addItem (label.get(), width, height);
    owned.push_back (std::move (label));
}

//==============================================================================
void StratusAudioProcessorEditor::buildSynthPage()
{
    for (int o = 0; o < 2; ++o)
    {
        auto& panel = makePanel (0, o == 0 ? "OSC A" : "OSC B", { o * 406, 0, 400, 306 }, oscId (o, "on"));
        addDisplay (panel, std::make_unique<WaveDisplay> (proc, o), 100);
        addCombo (panel, oscId (o, "wave"), "Wave");
        addKnob (panel, oscId (o, "morph"), "Morph");
        addKnob (panel, oscId (o, "oct"), "Octave", true);
        addKnob (panel, oscId (o, "semi"), "Semi", true);
        addKnob (panel, oscId (o, "fine"), "Fine", true);
        addKnob (panel, oscId (o, "level"), "Level");
        addKnob (panel, oscId (o, "pan"), "Pan", true);
        addKnob (panel, oscId (o, "unison"), "Unison");
        addKnob (panel, oscId (o, "detune"), "Detune");
        addKnob (panel, oscId (o, "spread"), "Spread");
    }

    {
        auto& panel = makePanel (0, "SUB / NOISE / VOICE", { 812, 0, 208, 306 });
        addKnob (panel, "subLevel", "Sub");
        addCombo (panel, "subOct", "Sub Octave");
        addKnob (panel, "noiseLevel", "Noise");
        addCombo (panel, "voiceMode", "Voice Mode");
        addKnob (panel, "polyphony", "Voices");
        addKnob (panel, "glide", "Glide");
        addKnob (panel, "bendRange", "Bend");
    }

    {
        auto& panel = makePanel (0, "FILTER", { 0, 312, 400, 276 });
        addDisplay (panel, std::make_unique<FilterDisplay> (proc.apvts), 72);
        addCombo (panel, "fltMode", "Mode");
        addKnob (panel, "fltCutoff", "Cutoff");
        addKnob (panel, "fltReso", "Resonance");
        addKnob (panel, "fltDrive", "Drive");
        addKnob (panel, "fltEnv", "Env Amt", true);
        addKnob (panel, "fltKey", "Key Track");
    }

    {
        auto& panel = makePanel (0, "AMP ENVELOPE", { 406, 312, 400, 276 });
        addDisplay (panel, std::make_unique<EnvelopeDisplay> (proc.apvts, "amp"), 154);
        addKnob (panel, "ampA", "Attack");
        addKnob (panel, "ampD", "Decay");
        addKnob (panel, "ampS", "Sustain");
        addKnob (panel, "ampR", "Release");
        addKnob (panel, "ampVel", "Velocity");
    }

    {
        auto& panel = makePanel (0, "MOD ENVELOPE", { 812, 312, 208, 276 });
        addDisplay (panel, std::make_unique<EnvelopeDisplay> (proc.apvts, "mod"), 72);
        addKnob (panel, "modA", "Attack");
        addKnob (panel, "modD", "Decay");
        addKnob (panel, "modS", "Sustain");
        addKnob (panel, "modR", "Release");
    }
}

void StratusAudioProcessorEditor::buildModPage()
{
    for (int i = 0; i < 2; ++i)
    {
        auto& panel = makePanel (1, "LFO " + String (i + 1), { i * 513, 0, 507, 212 });
        addDisplay (panel, std::make_unique<LfoDisplay> (proc.apvts, i), 90);
        addCombo (panel, lfoId (i, "Shape"), "Shape");
        addToggle (panel, lfoId (i, "Sync"), "Sync");
        addKnob (panel, lfoId (i, "Rate"), "Rate");
        addCombo (panel, lfoId (i, "Div"), "Sync Rate");
    }

    auto& matrix = makePanel (1, "MOD MATRIX", { 0, 218, 1020, 370 });
    for (int m = 0; m < numModSlots; ++m)
    {
        addText (matrix, String (m + 1), 24, knobH);
        addCombo (matrix, modId (m, "Src"), "Source", 170);
        addCombo (matrix, modId (m, "Dst"), "Destination", 190);
        addKnob (matrix, modId (m, "Amt"), "Amount", true);
        if (m % 2 == 0)
            addSpacer (matrix, 56, knobH);
    }
}

void StratusAudioProcessorEditor::buildFxPage()
{
    {
        auto& panel = makePanel (2, "ARPEGGIATOR", { 0, 0, 507, 130 }, "arpOn");
        addCombo (panel, "arpMode", "Mode");
        addCombo (panel, "arpRate", "Rate");
        addKnob (panel, "arpOct", "Octaves");
        addKnob (panel, "arpGate", "Gate");
    }
    {
        auto& panel = makePanel (2, "DISTORTION", { 513, 0, 253, 130 }, "distOn");
        addKnob (panel, "distDrive", "Drive");
        addKnob (panel, "distMix", "Mix");
    }
    {
        auto& panel = makePanel (2, "CHORUS", { 772, 0, 248, 130 }, "choOn");
        addKnob (panel, "choRate", "Rate");
        addKnob (panel, "choDepth", "Depth");
        addKnob (panel, "choMix", "Mix");
    }
    {
        auto& panel = makePanel (2, "DELAY", { 0, 136, 507, 130 }, "dlyOn");
        addCombo (panel, "dlyDiv", "Time");
        addKnob (panel, "dlyFb", "Feedback");
        addKnob (panel, "dlyMix", "Mix");
        addToggle (panel, "dlyPing", "Ping-Pong");
    }
    {
        auto& panel = makePanel (2, "REVERB", { 513, 136, 507, 130 }, "revOn");
        addKnob (panel, "revSize", "Size");
        addKnob (panel, "revDamp", "Damping");
        addKnob (panel, "revWidth", "Width");
        addKnob (panel, "revMix", "Mix");
    }
    {
        auto& panel = makePanel (2, "OUTPUT", { 0, 272, 1020, 316 });
        addDisplay (panel, std::make_unique<ScopeDisplay> (proc), 316 - Panel::headerHeight - Panel::gap - Panel::padding);
    }
}

void StratusAudioProcessorEditor::showPage (int index)
{
    currentPage = index;
    for (int i = 0; i < 3; ++i)
    {
        pages[(size_t) i].setVisible (i == index);
        tabs[(size_t) i].setToggleState (i == index, dontSendNotification);
    }
}

//==============================================================================
void StratusAudioProcessorEditor::rebuildPresetList()
{
    presetBox.clear (dontSendNotification);
    presetEntries.clear();

    const auto& factory = getFactoryPresets();
    String lastCategory;
    for (int i = 0; i < (int) factory.size(); ++i)
    {
        const auto& preset = factory[(size_t) i];
        if (preset.category != lastCategory)
        {
            presetBox.addSectionHeading (preset.category);
            lastCategory = preset.category;
        }
        presetBox.addItem (preset.name, i + 1);
        presetEntries.push_back ({ false, i, preset.name, i + 1 });
    }

    const auto user = proc.presetManager.getUserPresetNames();
    if (! user.isEmpty())
    {
        presetBox.addSectionHeading ("User");
        for (int j = 0; j < user.size(); ++j)
        {
            presetBox.addItem (user[j], 1000 + j);
            presetEntries.push_back ({ true, j, user[j], 1000 + j });
        }
    }

    shownPresetName = {};   // force the timer to refresh the displayed name
    shownFactoryIndex = -2;
}

void StratusAudioProcessorEditor::loadPresetEntry (int entryIndex)
{
    if (! isPositiveAndBelow (entryIndex, (int) presetEntries.size()))
        return;

    const auto& entry = presetEntries[(size_t) entryIndex];
    if (entry.isUser)
        proc.presetManager.loadUser (entry.name);
    else
        proc.loadFactoryPreset (entry.index);

    presetBox.setSelectedId (entry.itemId, dontSendNotification);
    shownPresetName = proc.presetManager.getCurrentName();
    shownFactoryIndex = proc.presetManager.getCurrentFactoryIndex();
}

void StratusAudioProcessorEditor::stepPreset (int delta)
{
    if (presetEntries.empty())
        return;

    int current = -1;
    const int factoryIndex = proc.presetManager.getCurrentFactoryIndex();
    const auto name = proc.presetManager.getCurrentName();
    for (int i = 0; i < (int) presetEntries.size(); ++i)
    {
        const auto& e = presetEntries[(size_t) i];
        if ((! e.isUser && e.index == factoryIndex) || (e.isUser && factoryIndex < 0 && e.name == name))
        {
            current = i;
            break;
        }
    }

    const int count = (int) presetEntries.size();
    const int next = current < 0 ? 0 : (current + delta + count) % count;
    loadPresetEntry (next);
}

void StratusAudioProcessorEditor::savePresetDialog()
{
    auto* window = new AlertWindow ("Save Preset", "Name your preset. It will be saved to Documents/Stratus/Presets.",
                                    MessageBoxIconType::NoIcon, this);
    window->addTextEditor ("name", proc.presetManager.getCurrentName());
    window->addButton ("Save", 1, KeyPress (KeyPress::returnKey));
    window->addButton ("Cancel", 0, KeyPress (KeyPress::escapeKey));

    SafePointer<StratusAudioProcessorEditor> safeThis (this);
    window->enterModalState (true, ModalCallbackFunction::create ([safeThis, window] (int result)
    {
        if (result != 1 || safeThis == nullptr)
            return;

        const auto name = window->getTextEditorContents ("name");
        if (safeThis->proc.presetManager.saveUser (name))
            safeThis->rebuildPresetList();
        else
            AlertWindow::showMessageBoxAsync (MessageBoxIconType::WarningIcon, "Save Preset", "Couldn't save the preset.");
    }), true);
}

//==============================================================================
void StratusAudioProcessorEditor::timerCallback()
{
    for (auto& [page, display] : displays)
        if (page == currentPage)
            display->refresh();

    voicesLabel.setText ("Voices " + String (proc.getActiveVoiceCount()), dontSendNotification);

    const auto name = proc.presetManager.getCurrentName();
    const int factoryIndex = proc.presetManager.getCurrentFactoryIndex();
    if (name != shownPresetName || factoryIndex != shownFactoryIndex)
    {
        shownPresetName = name;
        shownFactoryIndex = factoryIndex;

        int id = 0;
        for (const auto& e : presetEntries)
            if ((! e.isUser && factoryIndex >= 0 && e.index == factoryIndex)
                || (e.isUser && factoryIndex < 0 && e.name == name))
                id = e.itemId;

        if (id != 0)
            presetBox.setSelectedId (id, dontSendNotification);
        else
            presetBox.setText (name, dontSendNotification);
    }
}
