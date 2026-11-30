#include "Displays.h"
#include "LookAndFeel.h"
#include "Parameters.h"
#include "PluginProcessor.h"
#include <cmath>

namespace stratus
{
using namespace juce;

//==============================================================================
void DisplayBase::paintFrame (Graphics& g) const
{
    const auto b = getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (Palette::display);
    g.fillRoundedRectangle (b, 6.0f);

    g.setColour (Palette::panelEdge.withAlpha (0.5f));
    for (int i = 1; i < 4; ++i)
    {
        const float y = b.getY() + b.getHeight() * (float) i / 4.0f;
        g.drawHorizontalLine ((int) y, b.getX() + 4.0f, b.getRight() - 4.0f);
    }

    g.setColour (Palette::panelEdge);
    g.drawRoundedRectangle (b, 6.0f, 1.0f);
}

void DisplayBase::strokeAndFill (Graphics& g, const Path& line, float baselineY, bool enabled) const
{
    const auto b = getLocalBounds().toFloat();
    const auto colour = enabled ? Palette::accent : Palette::textDim;

    Path fill (line);
    fill.lineTo (line.getCurrentPosition().x, baselineY);
    fill.lineTo (line.getBounds().getX(), baselineY);
    fill.closeSubPath();

    g.setGradientFill (ColourGradient (colour.withAlpha (0.25f), 0.0f, b.getY(), colour.withAlpha (0.0f), 0.0f, b.getBottom(), false));
    g.fillPath (fill);

    g.setGradientFill (ColourGradient (colour, b.getX(), 0.0f, enabled ? Palette::accent2 : colour, b.getRight(), 0.0f, false));
    g.strokePath (line, PathStrokeType (2.0f, PathStrokeType::curved, PathStrokeType::rounded));
}

float DisplayBase::param (const String& id) const
{
    if (auto* v = apvts.getRawParameterValue (id))
        return v->load();
    return 0.0f;
}

//==============================================================================
WaveDisplay::WaveDisplay (StratusAudioProcessor& p, int oscIndex)
    : DisplayBase (p.apvts), proc (p), osc (oscIndex) {}

void WaveDisplay::refresh()
{
    const float key = param (oscId (osc, "wave")) * 1000.0f + param (oscId (osc, "morph")) * 10.0f + param (oscId (osc, "on"))
                    + param (oscId (osc, "unison")) * 100000.0f;
    if (key != lastKey)
    {
        lastKey = key;
        repaint();
    }
}

void WaveDisplay::paint (Graphics& g)
{
    paintFrame (g);

    const auto b = getLocalBounds().toFloat().reduced (8.0f, 10.0f);
    const auto& bank = proc.getDisplayBank();
    const bool enabled = param (oscId (osc, "on")) >= 0.5f;
    const int wave = (int) param (oscId (osc, "wave"));
    const float pos = jlimit (0.0f, (float) (Wave::Count - 1), (float) wave + param (oscId (osc, "morph")));
    const int unison = (int) param (oscId (osc, "unison"));

    // Faint copies hint at unison voices
    for (int u = unison - 1; u >= 0; --u)
    {
        Path line;
        const int points = (int) b.getWidth();
        const float shift = (float) u * 0.035f;
        for (int i = 0; i <= points; ++i)
        {
            float phase = (float) i / (float) points * 2.0f + shift;
            phase -= std::floor (phase);
            const float v = bank.read (pos, 0, phase);
            const float x = b.getX() + (float) i;
            const float y = b.getCentreY() - v * b.getHeight() * 0.48f;
            if (i == 0) line.startNewSubPath (x, y); else line.lineTo (x, y);
        }

        if (u == 0)
            strokeAndFill (g, line, b.getCentreY(), enabled);
        else
        {
            g.setColour ((enabled ? Palette::accent2 : Palette::textDim).withAlpha (0.18f));
            g.strokePath (line, PathStrokeType (1.0f));
        }
    }

    g.setColour (Palette::textDim);
    g.setFont (Font (FontOptions (11.0f)));
    String label = waveNames()[wave];
    if (param (oscId (osc, "morph")) > 0.005f && wave + 1 < Wave::Count)
        label << "  >  " << waveNames()[wave + 1];
    g.drawText (label, getLocalBounds().reduced (8, 4), Justification::topLeft);
}

//==============================================================================
EnvelopeDisplay::EnvelopeDisplay (AudioProcessorValueTreeState& s, String p) : DisplayBase (s), prefix (std::move (p)) {}

void EnvelopeDisplay::refresh()
{
    const float key = param (prefix + "A") * 1.0f + param (prefix + "D") * 17.0f + param (prefix + "S") * 131.0f + param (prefix + "R") * 1031.0f;
    if (key != lastKey)
    {
        lastKey = key;
        repaint();
    }
}

void EnvelopeDisplay::paint (Graphics& g)
{
    paintFrame (g);
    const auto b = getLocalBounds().toFloat().reduced (8.0f, 8.0f);

    const float a = std::sqrt (param (prefix + "A")), d = std::sqrt (param (prefix + "D"));
    const float s = param (prefix + "S"), r = std::sqrt (param (prefix + "R"));
    const float hold = 0.6f;
    const float total = jmax (0.001f, a + d + hold + r);
    const float scale = b.getWidth() / total;

    const float x0 = b.getX(), bottom = b.getBottom(), top = b.getY();
    const float xa = x0 + a * scale;
    const float xd = xa + d * scale;
    const float xs = xd + hold * scale;
    const float xr = xs + r * scale;
    const float ys = bottom - s * b.getHeight();

    Path p;
    p.startNewSubPath (x0, bottom);
    p.quadraticTo (x0 + (xa - x0) * 0.4f, top + (bottom - top) * 0.1f, xa, top);
    p.quadraticTo (xa + (xd - xa) * 0.25f, ys, xd, ys);
    p.lineTo (xs, ys);
    p.quadraticTo (xs + (xr - xs) * 0.25f, bottom, xr, bottom);

    strokeAndFill (g, p, bottom, true);

    g.setColour (Palette::accent2);
    for (auto pt : { Point<float> (xa, top), Point<float> (xd, ys), Point<float> (xs, ys) })
        g.fillEllipse (pt.x - 3.0f, pt.y - 3.0f, 6.0f, 6.0f);
}

//==============================================================================
void FilterDisplay::refresh()
{
    const float key = param ("fltMode") * 100000.0f + param ("fltCutoff") + param ("fltReso") * 7.0f;
    if (key != lastKey)
    {
        lastKey = key;
        repaint();
    }
}

void FilterDisplay::paint (Graphics& g)
{
    paintFrame (g);
    const auto b = getLocalBounds().toFloat().reduced (6.0f, 8.0f);

    const int mode = (int) param ("fltMode");
    const float cutoff = param ("fltCutoff");
    const float k = 2.0f - 1.96f * param ("fltReso");
    constexpr float minDb = -36.0f, maxDb = 24.0f;

    Path p;
    const int points = (int) b.getWidth();
    for (int i = 0; i <= points; ++i)
    {
        const float hz = 20.0f * std::pow (1000.0f, (float) i / (float) points);   // 20 Hz .. 20 kHz
        const float w = hz / cutoff;
        const float denom = std::sqrt (std::pow (1.0f - w * w, 2.0f) + std::pow (k * w, 2.0f));
        float mag = 1.0f;

        switch (mode)
        {
            case FilterMode::LP24:
            {
                const float d2 = std::sqrt (std::pow (1.0f - w * w, 2.0f) + 2.0f * w * w);
                mag = 1.0f / (denom * d2);
                break;
            }
            case FilterMode::HP:    mag = (w * w) / denom; break;
            case FilterMode::BP:    mag = (k * w) / denom; break;
            case FilterMode::Notch: mag = std::abs (1.0f - w * w) / denom; break;
            case FilterMode::LP12:
            default:                mag = 1.0f / denom; break;
        }

        const float db = jlimit (minDb, maxDb, Decibels::gainToDecibels (mag, minDb));
        const float x = b.getX() + (float) i;
        const float y = jmap (db, minDb, maxDb, b.getBottom(), b.getY());
        if (i == 0) p.startNewSubPath (x, y); else p.lineTo (x, y);
    }

    strokeAndFill (g, p, b.getBottom(), true);
}

//==============================================================================
LfoDisplay::LfoDisplay (AudioProcessorValueTreeState& s, int lfoIndex) : DisplayBase (s), lfo (lfoIndex) {}

void LfoDisplay::refresh()
{
    const float key = param (lfoId (lfo, "Shape"));
    if (key != lastKey)
    {
        lastKey = key;
        repaint();
    }
}

void LfoDisplay::paint (Graphics& g)
{
    paintFrame (g);
    const auto b = getLocalBounds().toFloat().reduced (8.0f, 10.0f);
    const int shape = (int) param (lfoId (lfo, "Shape"));

    static const float randomSteps[] = { 0.3f, -0.7f, 0.9f, -0.2f, 0.55f, -0.9f, 0.1f, 0.75f, -0.45f };
    auto value = [shape] (float t) -> float
    {
        const float cyc = t * 2.0f;              // two cycles across the display
        const int c = (int) cyc;
        const float p = cyc - (float) c;
        switch (shape)
        {
            case LfoShape::Triangle:   return p < 0.5f ? 4.0f * p - 1.0f : 3.0f - 4.0f * p;
            case LfoShape::SawUp:      return 2.0f * p - 1.0f;
            case LfoShape::SawDown:    return 1.0f - 2.0f * p;
            case LfoShape::Square:     return p < 0.5f ? 1.0f : -1.0f;
            case LfoShape::SampleHold: return randomSteps[(int) (t * 8.0f) % 9];
            case LfoShape::SmoothRandom:
            {
                const float st = t * 8.0f;
                const int i = (int) st;
                const float f = st - (float) i;
                const float a = randomSteps[i % 9], bb = randomSteps[(i + 1) % 9];
                return a + (bb - a) * (0.5f - 0.5f * std::cos (MathConstants<float>::pi * f));
            }
            case LfoShape::Sine:
            default:                   return std::sin (MathConstants<float>::twoPi * p);
        }
    };

    Path p;
    const int points = (int) b.getWidth() * 2;
    for (int i = 0; i <= points; ++i)
    {
        const float t = jmin (0.9999f, (float) i / (float) points);
        const float x = b.getX() + t * b.getWidth();
        const float y = b.getCentreY() - value (t) * b.getHeight() * 0.48f;
        if (i == 0) p.startNewSubPath (x, y); else p.lineTo (x, y);
    }
    strokeAndFill (g, p, b.getCentreY(), true);
}

//==============================================================================
ScopeDisplay::ScopeDisplay (StratusAudioProcessor& p) : DisplayBase (p.apvts), proc (p)
{
    samples.resize (2048);
}

void ScopeDisplay::refresh()
{
    proc.copyScope (samples.data(), (int) samples.size());
    repaint();
}

void ScopeDisplay::paint (Graphics& g)
{
    paintFrame (g);
    const auto b = getLocalBounds().toFloat().reduced (8.0f, 10.0f);

    // Find a rising zero crossing so the waveform holds still.
    const int window = 1024;
    int start = 0;
    for (int i = 1; i < (int) samples.size() - window; ++i)
        if (samples[(size_t) i - 1] <= 0.0f && samples[(size_t) i] > 0.0f) { start = i; break; }

    float peak = 0.05f;
    for (int i = 0; i < window; ++i)
        peak = jmax (peak, std::abs (samples[(size_t) (start + i)]));

    Path p;
    for (int i = 0; i < window; ++i)
    {
        const float x = b.getX() + b.getWidth() * (float) i / (float) (window - 1);
        const float y = b.getCentreY() - samples[(size_t) (start + i)] / peak * b.getHeight() * 0.45f;
        if (i == 0) p.startNewSubPath (x, y); else p.lineTo (x, y);
    }
    strokeAndFill (g, p, b.getCentreY(), true);
}
} // namespace stratus
