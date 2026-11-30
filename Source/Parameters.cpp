#include "Parameters.h"

namespace stratus
{
using namespace juce;

StringArray waveNames()       { return { "Sine", "Triangle", "Saw", "Square", "Pulse", "Organ", "Glass", "Vocal", "Digital", "Hollow" }; }
StringArray filterModeNames() { return { "Low Pass 12", "Low Pass 24", "High Pass", "Band Pass", "Notch" }; }
StringArray lfoShapeNames()   { return { "Sine", "Triangle", "Saw Up", "Saw Down", "Square", "Sample & Hold", "Smooth Random" }; }
StringArray divisionNames()   { return { "4 Bars", "2 Bars", "1 Bar", "1/2", "1/4 D", "1/4", "1/4 T", "1/8 D", "1/8", "1/8 T", "1/16 D", "1/16", "1/16 T", "1/32" }; }
StringArray arpRateNames()    { return { "1/4", "1/8", "1/8 T", "1/16", "1/16 T", "1/32" }; }
StringArray arpModeNames()    { return { "Up", "Down", "Up/Down", "Random", "As Played" }; }
StringArray voiceModeNames()  { return { "Poly", "Mono", "Legato" }; }
StringArray subOctaveNames()  { return { "-1 Oct", "-2 Oct" }; }
StringArray modSourceNames()  { return { "None", "LFO 1", "LFO 2", "Mod Env", "Amp Env", "Velocity", "Mod Wheel", "Aftertouch", "Key", "Random" }; }
StringArray modDestNames()    { return { "None", "Pitch", "Osc A Pitch", "Osc B Pitch", "Vibrato", "Osc A Morph", "Osc B Morph",
                                         "Osc A Level", "Osc B Level", "Noise Level", "Unison Detune", "Filter Cutoff",
                                         "Resonance", "Amp", "Pan" }; }

double divisionBeats (int d)
{
    static const double beats[] = { 16.0, 8.0, 4.0, 2.0, 1.5, 1.0, 2.0 / 3.0, 0.75, 0.5, 1.0 / 3.0, 0.375, 0.25, 1.0 / 6.0, 0.125 };
    return beats[jlimit (0, 13, d)];
}

double arpRateBeats (int r)
{
    static const double beats[] = { 1.0, 0.5, 1.0 / 3.0, 0.25, 1.0 / 6.0, 0.125 };
    return beats[jlimit (0, 5, r)];
}

String oscId (int osc, const char* s)  { return String (osc == 0 ? "oscA_" : "oscB_") + s; }
String lfoId (int lfo, const char* s)  { return "lfo" + String (lfo + 1) + s; }
String modId (int slot, const char* s) { return "m" + String (slot + 1) + s; }

namespace
{
using Layout = AudioProcessorValueTreeState::ParameterLayout;
using Formatter = String (*) (float, int);

String fmtPercent (float v, int)   { return String (roundToInt (v * 100.0f)) + "%"; }
String fmtBipolar (float v, int)   { auto i = roundToInt (v * 100.0f); return (i > 0 ? "+" : "") + String (i) + "%"; }
String fmtHz (float v, int)        { return v < 1000.0f ? String (v, v < 100.0f ? 1 : 0) + " Hz" : String (v / 1000.0f, 2) + " kHz"; }
String fmtRate (float v, int)      { return String (v, v < 1.0f ? 2 : 1) + " Hz"; }
String fmtTime (float v, int)      { return v < 1.0f ? String (roundToInt (v * 1000.0f)) + " ms" : String (v, 2) + " s"; }
String fmtDb (float v, int)        { return v <= -59.9f ? String ("-inf") : String (v, 1) + " dB"; }
String fmtCents (float v, int)     { auto i = roundToInt (v); return (i > 0 ? "+" : "") + String (i) + " ct"; }

NormalisableRange<float> skewed (float min, float max, float centre)
{
    NormalisableRange<float> r (min, max);
    r.setSkewForCentre (centre);
    return r;
}

void addFloat (Layout& l, const String& id, const String& name, NormalisableRange<float> range, float def, Formatter fmt)
{
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name, range, def,
                                                  AudioParameterFloatAttributes().withStringFromValueFunction (fmt)));
}

void addChoice (Layout& l, const String& id, const String& name, const StringArray& choices, int def)
{
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { id, 1 }, name, choices, def));
}

void addInt (Layout& l, const String& id, const String& name, int min, int max, int def)
{
    l.add (std::make_unique<AudioParameterInt> (ParameterID { id, 1 }, name, min, max, def));
}

void addBool (Layout& l, const String& id, const String& name, bool def)
{
    l.add (std::make_unique<AudioParameterBool> (ParameterID { id, 1 }, name, def));
}
} // namespace

AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    Layout l;

    // Global / voicing
    addFloat  (l, "master", "Master Volume", { -60.0f, 6.0f, 0.1f }, -6.0f, fmtDb);
    addChoice (l, "voiceMode", "Voice Mode", voiceModeNames(), VoiceMode::Poly);
    addInt    (l, "polyphony", "Polyphony", 1, maxVoices, maxVoices);
    addFloat  (l, "glide", "Glide", skewed (0.0f, 2.0f, 0.25f), 0.0f, fmtTime);
    addInt    (l, "bendRange", "Bend Range", 0, 24, 2);

    // Oscillators
    for (int o = 0; o < 2; ++o)
    {
        const String n = o == 0 ? "Osc A " : "Osc B ";
        addBool   (l, oscId (o, "on"), n + "On", o == 0);
        addChoice (l, oscId (o, "wave"), n + "Wave", waveNames(), o == 0 ? Wave::Saw : Wave::Square);
        addFloat  (l, oscId (o, "morph"), n + "Morph", { 0.0f, 1.0f }, 0.0f, fmtPercent);
        addInt    (l, oscId (o, "oct"), n + "Octave", -3, 3, 0);
        addInt    (l, oscId (o, "semi"), n + "Semitone", -12, 12, 0);
        addFloat  (l, oscId (o, "fine"), n + "Fine", { -100.0f, 100.0f }, 0.0f, fmtCents);
        addFloat  (l, oscId (o, "level"), n + "Level", { 0.0f, 1.0f }, o == 0 ? 0.8f : 0.6f, fmtPercent);
        addFloat  (l, oscId (o, "pan"), n + "Pan", { -1.0f, 1.0f }, 0.0f, fmtBipolar);
        addInt    (l, oscId (o, "unison"), n + "Unison", 1, maxUnison, 1);
        addFloat  (l, oscId (o, "detune"), n + "Detune", { 0.0f, 1.0f }, 0.25f, fmtPercent);
        addFloat  (l, oscId (o, "spread"), n + "Spread", { 0.0f, 1.0f }, 0.6f, fmtPercent);
    }

    addFloat  (l, "subLevel", "Sub Level", { 0.0f, 1.0f }, 0.0f, fmtPercent);
    addChoice (l, "subOct", "Sub Octave", subOctaveNames(), 0);
    addFloat  (l, "noiseLevel", "Noise Level", { 0.0f, 1.0f }, 0.0f, fmtPercent);

    // Filter
    addChoice (l, "fltMode", "Filter Mode", filterModeNames(), FilterMode::LP12);
    addFloat  (l, "fltCutoff", "Filter Cutoff", skewed (20.0f, 20000.0f, 1000.0f), 12000.0f, fmtHz);
    addFloat  (l, "fltReso", "Filter Resonance", { 0.0f, 1.0f }, 0.1f, fmtPercent);
    addFloat  (l, "fltDrive", "Filter Drive", { 0.0f, 1.0f }, 0.0f, fmtPercent);
    addFloat  (l, "fltEnv", "Filter Env Amount", { -1.0f, 1.0f }, 0.0f, fmtBipolar);
    addFloat  (l, "fltKey", "Filter Key Track", { 0.0f, 1.0f }, 0.0f, fmtPercent);

    // Envelopes
    addFloat (l, "ampA", "Amp Attack", skewed (0.001f, 10.0f, 0.5f), 0.005f, fmtTime);
    addFloat (l, "ampD", "Amp Decay", skewed (0.001f, 10.0f, 0.5f), 0.3f, fmtTime);
    addFloat (l, "ampS", "Amp Sustain", { 0.0f, 1.0f }, 0.8f, fmtPercent);
    addFloat (l, "ampR", "Amp Release", skewed (0.001f, 10.0f, 0.5f), 0.25f, fmtTime);
    addFloat (l, "ampVel", "Amp Velocity", { 0.0f, 1.0f }, 0.5f, fmtPercent);
    addFloat (l, "modA", "Mod Env Attack", skewed (0.001f, 10.0f, 0.5f), 0.005f, fmtTime);
    addFloat (l, "modD", "Mod Env Decay", skewed (0.001f, 10.0f, 0.5f), 0.5f, fmtTime);
    addFloat (l, "modS", "Mod Env Sustain", { 0.0f, 1.0f }, 0.0f, fmtPercent);
    addFloat (l, "modR", "Mod Env Release", skewed (0.001f, 10.0f, 0.5f), 0.3f, fmtTime);

    // LFOs
    for (int i = 0; i < 2; ++i)
    {
        const String n = "LFO " + String (i + 1) + " ";
        addChoice (l, lfoId (i, "Shape"), n + "Shape", lfoShapeNames(), i == 0 ? LfoShape::Sine : LfoShape::Triangle);
        addFloat  (l, lfoId (i, "Rate"), n + "Rate", skewed (0.01f, 20.0f, 2.0f), i == 0 ? 2.0f : 0.3f, fmtRate);
        addBool   (l, lfoId (i, "Sync"), n + "Sync", false);
        addChoice (l, lfoId (i, "Div"), n + "Division", divisionNames(), Div::Quarter);
    }

    // Mod matrix
    for (int m = 0; m < numModSlots; ++m)
    {
        const String n = "Mod " + String (m + 1) + " ";
        addChoice (l, modId (m, "Src"), n + "Source", modSourceNames(), ModSrc::None);
        addChoice (l, modId (m, "Dst"), n + "Destination", modDestNames(), ModDst::None);
        addFloat  (l, modId (m, "Amt"), n + "Amount", { -1.0f, 1.0f }, 0.0f, fmtBipolar);
    }

    // Arpeggiator
    addBool   (l, "arpOn", "Arp On", false);
    addChoice (l, "arpMode", "Arp Mode", arpModeNames(), ArpMode::Up);
    addChoice (l, "arpRate", "Arp Rate", arpRateNames(), ArpRate::Sixteenth);
    addInt    (l, "arpOct", "Arp Octaves", 1, 4, 1);
    addFloat  (l, "arpGate", "Arp Gate", { 0.05f, 1.0f }, 0.6f, fmtPercent);

    // Effects
    addBool  (l, "distOn", "Distortion On", false);
    addFloat (l, "distDrive", "Distortion Drive", { 0.0f, 1.0f }, 0.4f, fmtPercent);
    addFloat (l, "distMix", "Distortion Mix", { 0.0f, 1.0f }, 0.5f, fmtPercent);

    addBool  (l, "choOn", "Chorus On", false);
    addFloat (l, "choRate", "Chorus Rate", skewed (0.05f, 5.0f, 0.8f), 0.6f, fmtRate);
    addFloat (l, "choDepth", "Chorus Depth", { 0.0f, 1.0f }, 0.35f, fmtPercent);
    addFloat (l, "choMix", "Chorus Mix", { 0.0f, 1.0f }, 0.4f, fmtPercent);

    addBool   (l, "dlyOn", "Delay On", false);
    addChoice (l, "dlyDiv", "Delay Time", divisionNames(), Div::EighthDot);
    addFloat  (l, "dlyFb", "Delay Feedback", { 0.0f, 0.95f }, 0.35f, fmtPercent);
    addFloat  (l, "dlyMix", "Delay Mix", { 0.0f, 1.0f }, 0.25f, fmtPercent);
    addBool   (l, "dlyPing", "Delay Ping-Pong", true);

    addBool  (l, "revOn", "Reverb On", false);
    addFloat (l, "revSize", "Reverb Size", { 0.0f, 1.0f }, 0.7f, fmtPercent);
    addFloat (l, "revDamp", "Reverb Damping", { 0.0f, 1.0f }, 0.4f, fmtPercent);
    addFloat (l, "revWidth", "Reverb Width", { 0.0f, 1.0f }, 1.0f, fmtPercent);
    addFloat (l, "revMix", "Reverb Mix", { 0.0f, 1.0f }, 0.3f, fmtPercent);

    return l;
}
} // namespace stratus
