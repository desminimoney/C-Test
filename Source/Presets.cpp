#include "Presets.h"
#include "Parameters.h"

namespace stratus
{
using namespace juce;

namespace
{
// Shorthands so the preset table stays readable.
constexpr float on = 1.0f, off = 0.0f;
namespace W = Wave;
namespace F = FilterMode;
namespace L = LfoShape;
namespace D = Div;
namespace S = ModSrc;
namespace T = ModDst;

std::vector<FactoryPreset> makeFactoryPresets()
{
    return {
        { "Init", "Init", {} },

        //==================================================================== Pads
        { "Silk Pad", "Pads", {
            { "oscA_wave", W::Saw }, { "oscA_unison", 5 }, { "oscA_detune", 0.35f }, { "oscA_spread", 0.8f }, { "oscA_level", 0.7f },
            { "oscB_on", on }, { "oscB_wave", W::Hollow }, { "oscB_fine", 7 }, { "oscB_unison", 3 }, { "oscB_detune", 0.3f }, { "oscB_level", 0.5f },
            { "fltMode", F::LP24 }, { "fltCutoff", 2200 }, { "fltReso", 0.15f }, { "fltEnv", 0.2f },
            { "modA", 1.5f }, { "modD", 3.0f }, { "modS", 0.3f }, { "modR", 2.5f },
            { "ampA", 1.2f }, { "ampD", 2.0f }, { "ampS", 0.8f }, { "ampR", 2.5f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 0.25f }, { "lfo2Shape", L::Triangle }, { "lfo2Rate", 0.11f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Cutoff }, { "m1Amt", 0.12f },
            { "m2Src", S::Lfo2 }, { "m2Dst", T::OscAMorph }, { "m2Amt", 0.25f },
            { "choOn", on }, { "choRate", 0.4f }, { "choDepth", 0.4f }, { "choMix", 0.4f },
            { "revOn", on }, { "revSize", 0.85f }, { "revDamp", 0.4f }, { "revMix", 0.4f } } },

        { "Warm Analog Pad", "Pads", {
            { "oscA_wave", W::Saw }, { "oscA_unison", 3 }, { "oscA_detune", 0.25f },
            { "oscB_on", on }, { "oscB_wave", W::Saw }, { "oscB_fine", -9 }, { "oscB_unison", 3 }, { "oscB_level", 0.6f },
            { "subLevel", 0.3f },
            { "fltMode", F::LP24 }, { "fltCutoff", 1400 }, { "fltReso", 0.25f }, { "fltEnv", 0.35f }, { "fltDrive", 0.2f },
            { "modA", 0.8f }, { "modD", 2.5f }, { "modS", 0.4f }, { "modR", 2.0f },
            { "ampA", 0.6f }, { "ampD", 1.0f }, { "ampS", 0.9f }, { "ampR", 1.8f },
            { "lfo1Shape", L::Triangle }, { "lfo1Rate", 0.15f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Cutoff }, { "m1Amt", 0.08f },
            { "choOn", on }, { "choMix", 0.3f },
            { "revOn", on }, { "revSize", 0.7f }, { "revMix", 0.3f } } },

        { "Glass Choir", "Pads", {
            { "oscA_wave", W::Vocal }, { "oscA_morph", 0.3f }, { "oscA_unison", 5 }, { "oscA_detune", 0.3f }, { "oscA_spread", 1.0f },
            { "oscB_on", on }, { "oscB_wave", W::Glass }, { "oscB_oct", 1 }, { "oscB_unison", 3 }, { "oscB_level", 0.35f },
            { "fltCutoff", 5000 }, { "fltReso", 0.1f },
            { "ampA", 1.5f }, { "ampD", 2.0f }, { "ampS", 0.85f }, { "ampR", 3.0f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 5.0f }, { "lfo2Shape", L::SmoothRandom }, { "lfo2Rate", 0.3f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Vibrato }, { "m1Amt", 0.06f },
            { "m2Src", S::Lfo2 }, { "m2Dst", T::OscAMorph }, { "m2Amt", 0.35f },
            { "dlyOn", on }, { "dlyDiv", D::QuarterDot }, { "dlyFb", 0.35f }, { "dlyMix", 0.2f },
            { "revOn", on }, { "revSize", 0.9f }, { "revMix", 0.5f } } },

        { "Evolving Digital", "Pads", {
            { "oscA_wave", W::Digital }, { "oscA_unison", 4 }, { "oscA_detune", 0.2f },
            { "oscB_on", on }, { "oscB_wave", W::Glass }, { "oscB_semi", 7 }, { "oscB_unison", 2 }, { "oscB_level", 0.5f },
            { "fltCutoff", 3000 }, { "fltReso", 0.3f },
            { "ampA", 2.0f }, { "ampD", 3.0f }, { "ampS", 0.8f }, { "ampR", 3.5f },
            { "lfo1Shape", L::Triangle }, { "lfo1Sync", on }, { "lfo1Div", D::Bars2 },
            { "lfo2Shape", L::Sine }, { "lfo2Rate", 0.07f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::OscAMorph }, { "m1Amt", 0.9f },
            { "m2Src", S::Lfo2 }, { "m2Dst", T::OscBMorph }, { "m2Amt", 0.6f },
            { "m3Src", S::Lfo2 }, { "m3Dst", T::Cutoff }, { "m3Amt", 0.15f },
            { "dlyOn", on }, { "dlyDiv", D::EighthDot }, { "dlyFb", 0.45f }, { "dlyMix", 0.25f }, { "dlyPing", on },
            { "revOn", on }, { "revSize", 0.9f }, { "revMix", 0.5f } } },

        //============================================================= Atmospheres
        { "Dark Matter", "Atmospheres", {
            { "oscA_wave", W::Hollow }, { "oscA_oct", -1 }, { "oscA_unison", 6 }, { "oscA_detune", 0.5f }, { "oscA_spread", 1.0f },
            { "noiseLevel", 0.15f },
            { "fltMode", F::LP24 }, { "fltCutoff", 600 }, { "fltReso", 0.45f },
            { "ampA", 3.0f }, { "ampS", 1.0f }, { "ampR", 5.0f },
            { "lfo1Shape", L::SmoothRandom }, { "lfo1Rate", 0.2f }, { "lfo2Shape", L::Sine }, { "lfo2Rate", 0.05f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Cutoff }, { "m1Amt", 0.25f },
            { "m2Src", S::Lfo2 }, { "m2Dst", T::Pan }, { "m2Amt", 0.5f },
            { "distOn", on }, { "distDrive", 0.3f }, { "distMix", 0.3f },
            { "revOn", on }, { "revSize", 0.95f }, { "revDamp", 0.6f }, { "revMix", 0.6f } } },

        { "Ocean Air", "Atmospheres", {
            { "master", -1 },
            { "oscA_wave", W::Sine }, { "oscA_level", 0.3f }, { "noiseLevel", 0.6f },
            { "fltMode", F::BP }, { "fltCutoff", 1200 }, { "fltReso", 0.6f },
            { "ampA", 2.5f }, { "ampS", 1.0f }, { "ampR", 4.0f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 0.08f }, { "lfo2Shape", L::SmoothRandom }, { "lfo2Rate", 0.3f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Cutoff }, { "m1Amt", 0.5f },
            { "m2Src", S::Lfo2 }, { "m2Dst", T::Pan }, { "m2Amt", 0.6f },
            { "revOn", on }, { "revSize", 0.9f }, { "revMix", 0.5f } } },

        { "Frozen Lake", "Atmospheres", {
            { "oscA_wave", W::Glass }, { "oscA_unison", 3 }, { "oscA_detune", 0.15f },
            { "oscB_on", on }, { "oscB_wave", W::Sine }, { "oscB_oct", 2 }, { "oscB_level", 0.3f },
            { "fltCutoff", 7000 },
            { "ampA", 0.9f }, { "ampD", 4.0f }, { "ampS", 0.5f }, { "ampR", 4.0f },
            { "choOn", on }, { "choMix", 0.3f },
            { "dlyOn", on }, { "dlyDiv", D::Quarter }, { "dlyFb", 0.5f }, { "dlyMix", 0.3f }, { "dlyPing", on },
            { "revOn", on }, { "revSize", 0.95f }, { "revMix", 0.55f } } },

        //=================================================================== Leads
        { "Super Lead", "Leads", {
            { "oscA_wave", W::Saw }, { "oscA_unison", 7 }, { "oscA_detune", 0.45f }, { "oscA_spread", 0.7f },
            { "oscB_on", on }, { "oscB_wave", W::Saw }, { "oscB_oct", 1 }, { "oscB_unison", 3 }, { "oscB_detune", 0.3f }, { "oscB_level", 0.4f },
            { "fltCutoff", 6000 }, { "fltReso", 0.2f }, { "fltEnv", 0.2f },
            { "modA", 0.01f }, { "modD", 0.4f }, { "modS", 0.3f },
            { "ampA", 0.003f }, { "ampD", 0.2f }, { "ampS", 0.9f }, { "ampR", 0.25f },
            { "voiceMode", VoiceMode::Legato }, { "glide", 0.06f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 5.5f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Vibrato }, { "m1Amt", 0.04f },
            { "dlyOn", on }, { "dlyDiv", D::EighthDot }, { "dlyFb", 0.3f }, { "dlyMix", 0.2f },
            { "revOn", on }, { "revSize", 0.5f }, { "revMix", 0.2f } } },

        { "Square Hero", "Leads", {
            { "oscA_wave", W::Square },
            { "oscB_on", on }, { "oscB_wave", W::Pulse }, { "oscB_fine", 8 }, { "oscB_level", 0.5f },
            { "fltMode", F::LP24 }, { "fltCutoff", 3500 }, { "fltReso", 0.3f }, { "fltEnv", 0.3f }, { "fltDrive", 0.3f },
            { "voiceMode", VoiceMode::Mono }, { "glide", 0.08f },
            { "ampD", 0.3f }, { "ampS", 0.85f }, { "ampR", 0.2f },
            { "dlyOn", on }, { "dlyDiv", D::Eighth }, { "dlyFb", 0.25f }, { "dlyMix", 0.15f } } },

        { "Sine Whistle", "Leads", {
            { "oscA_wave", W::Sine },
            { "oscB_on", on }, { "oscB_wave", W::Triangle }, { "oscB_oct", 1 }, { "oscB_level", 0.2f },
            { "voiceMode", VoiceMode::Legato }, { "glide", 0.12f },
            { "ampA", 0.05f }, { "ampR", 0.3f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 5.0f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Vibrato }, { "m1Amt", 0.12f },
            { "dlyOn", on }, { "dlyDiv", D::Quarter }, { "dlyFb", 0.35f }, { "dlyMix", 0.25f },
            { "revOn", on }, { "revMix", 0.3f } } },

        { "Vocal Lead", "Leads", {
            { "master", 0 },
            { "oscA_wave", W::Vocal }, { "oscA_morph", 0.5f }, { "oscA_unison", 2 }, { "oscA_detune", 0.1f },
            { "fltCutoff", 6000 },
            { "voiceMode", VoiceMode::Legato }, { "glide", 0.1f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 5.0f }, { "lfo2Shape", L::Sine }, { "lfo2Rate", 0.4f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Vibrato }, { "m1Amt", 0.07f },
            { "m2Src", S::Lfo2 }, { "m2Dst", T::OscAMorph }, { "m2Amt", 0.4f },
            { "m3Src", S::ModWheel }, { "m3Dst", T::Cutoff }, { "m3Amt", -0.4f },
            { "choOn", on }, { "choMix", 0.3f },
            { "revOn", on }, { "revMix", 0.25f } } },

        { "Hollow Flute", "Leads", {
            { "master", -2 },
            { "oscA_wave", W::Hollow }, { "noiseLevel", 0.08f },
            { "fltCutoff", 3000 },
            { "voiceMode", VoiceMode::Legato }, { "glide", 0.06f },
            { "ampA", 0.08f }, { "ampR", 0.3f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 5.0f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Vibrato }, { "m1Amt", 0.06f },
            { "m2Src", S::Aftertouch }, { "m2Dst", T::Cutoff }, { "m2Amt", 0.3f },
            { "revOn", on }, { "revMix", 0.3f } } },

        //==================================================================== Bass
        { "Sub Bass", "Bass", {
            { "oscA_wave", W::Sine }, { "oscA_oct", -1 }, { "oscA_level", 0.9f },
            { "oscB_on", on }, { "oscB_wave", W::Triangle }, { "oscB_oct", -1 }, { "oscB_level", 0.3f },
            { "fltCutoff", 800 },
            { "ampA", 0.003f }, { "ampD", 0.5f }, { "ampS", 1.0f }, { "ampR", 0.1f },
            { "voiceMode", VoiceMode::Legato }, { "glide", 0.03f } } },

        { "Reese Bass", "Bass", {
            { "oscA_wave", W::Saw }, { "oscA_oct", -1 }, { "oscA_unison", 4 }, { "oscA_detune", 0.4f }, { "oscA_spread", 0.3f },
            { "oscB_on", on }, { "oscB_wave", W::Saw }, { "oscB_oct", -1 }, { "oscB_fine", -15 }, { "oscB_unison", 2 },
            { "subLevel", 0.5f }, { "subOct", 1 },
            { "fltMode", F::LP24 }, { "fltCutoff", 900 }, { "fltReso", 0.2f }, { "fltDrive", 0.4f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 0.3f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Cutoff }, { "m1Amt", 0.15f },
            { "voiceMode", VoiceMode::Mono },
            { "ampR", 0.15f },
            { "distOn", on }, { "distDrive", 0.25f }, { "distMix", 0.3f } } },

        { "Acid Line", "Bass", {
            { "oscA_wave", W::Saw },
            { "fltMode", F::LP24 }, { "fltCutoff", 400 }, { "fltReso", 0.75f }, { "fltEnv", 0.65f }, { "fltDrive", 0.5f },
            { "modA", 0.001f }, { "modD", 0.25f }, { "modS", 0.0f }, { "modR", 0.2f },
            { "ampA", 0.001f }, { "ampD", 0.3f }, { "ampS", 0.6f }, { "ampR", 0.1f },
            { "voiceMode", VoiceMode::Legato }, { "glide", 0.05f },
            { "m1Src", S::Velocity }, { "m1Dst", T::Cutoff }, { "m1Amt", 0.25f },
            { "distOn", on }, { "distDrive", 0.4f }, { "distMix", 0.5f } } },

        { "Pluck Bass", "Bass", {
            { "oscA_wave", W::Square }, { "oscA_oct", -1 },
            { "oscB_on", on }, { "oscB_wave", W::Saw }, { "oscB_oct", -1 }, { "oscB_fine", 5 }, { "oscB_level", 0.5f },
            { "fltMode", F::LP24 }, { "fltCutoff", 300 }, { "fltReso", 0.35f }, { "fltEnv", 0.55f },
            { "modD", 0.25f }, { "modS", 0.0f },
            { "ampD", 0.4f }, { "ampS", 0.3f }, { "ampR", 0.1f },
            { "voiceMode", VoiceMode::Mono } } },

        { "Growl Bass", "Bass", {
            { "oscA_wave", W::Digital }, { "oscA_oct", -1 }, { "oscA_morph", 0.2f },
            { "subLevel", 0.4f }, { "subOct", 1 },
            { "fltCutoff", 1500 }, { "fltReso", 0.5f },
            { "lfo1Shape", L::Triangle }, { "lfo1Sync", on }, { "lfo1Div", D::Eighth },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::OscAMorph }, { "m1Amt", 0.7f },
            { "m2Src", S::Lfo1 }, { "m2Dst", T::Cutoff }, { "m2Amt", 0.25f },
            { "voiceMode", VoiceMode::Mono },
            { "ampR", 0.12f },
            { "distOn", on }, { "distDrive", 0.6f }, { "distMix", 0.6f } } },

        //==================================================================== Keys
        { "Electric Keys", "Keys", {
            { "oscA_wave", W::Sine },
            { "oscB_on", on }, { "oscB_wave", W::Glass }, { "oscB_oct", 1 }, { "oscB_level", 0.25f },
            { "fltCutoff", 4500 }, { "fltEnv", 0.2f }, { "modD", 0.8f }, { "modS", 0.2f },
            { "ampA", 0.002f }, { "ampD", 2.5f }, { "ampS", 0.25f }, { "ampR", 0.5f }, { "ampVel", 0.8f },
            { "m1Src", S::Velocity }, { "m1Dst", T::OscBLevel }, { "m1Amt", 0.4f },
            { "choOn", on }, { "choRate", 0.6f }, { "choDepth", 0.3f }, { "choMix", 0.4f },
            { "revOn", on }, { "revSize", 0.5f }, { "revMix", 0.2f } } },

        { "Organ Drawbars", "Keys", {
            { "oscA_wave", W::Organ },
            { "oscB_on", on }, { "oscB_wave", W::Organ }, { "oscB_oct", 1 }, { "oscB_level", 0.3f },
            { "ampA", 0.003f }, { "ampD", 0.1f }, { "ampS", 1.0f }, { "ampR", 0.08f }, { "ampVel", 0.0f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 6.0f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Vibrato }, { "m1Amt", 0.05f },
            { "choOn", on }, { "choRate", 1.5f }, { "choDepth", 0.25f }, { "choMix", 0.5f },
            { "distOn", on }, { "distDrive", 0.15f }, { "distMix", 0.3f } } },

        { "Soft Felt Keys", "Keys", {
            { "oscA_wave", W::Triangle },
            { "oscB_on", on }, { "oscB_wave", W::Saw }, { "oscB_level", 0.3f },
            { "fltCutoff", 2500 }, { "fltEnv", 0.4f }, { "fltKey", 0.5f }, { "modD", 1.2f }, { "modS", 0.1f },
            { "ampD", 3.0f }, { "ampS", 0.0f }, { "ampR", 0.4f }, { "ampVel", 0.8f },
            { "revOn", on }, { "revSize", 0.6f }, { "revMix", 0.25f } } },

        //================================================================== Plucks
        { "Bright Pluck", "Plucks", {
            { "oscA_wave", W::Saw }, { "oscA_unison", 3 }, { "oscA_detune", 0.2f },
            { "oscB_on", on }, { "oscB_wave", W::Square }, { "oscB_oct", 1 }, { "oscB_level", 0.3f },
            { "fltMode", F::LP24 }, { "fltCutoff", 500 }, { "fltReso", 0.25f }, { "fltEnv", 0.6f },
            { "modD", 0.3f }, { "modS", 0.0f },
            { "ampD", 0.5f }, { "ampS", 0.0f }, { "ampR", 0.3f },
            { "dlyOn", on }, { "dlyDiv", D::EighthDot }, { "dlyFb", 0.35f }, { "dlyMix", 0.25f }, { "dlyPing", on },
            { "revOn", on }, { "revSize", 0.5f }, { "revMix", 0.2f } } },

        { "Kalimba", "Plucks", {
            { "oscA_wave", W::Glass },
            { "oscB_on", on }, { "oscB_wave", W::Sine }, { "oscB_oct", 2 }, { "oscB_level", 0.2f },
            { "fltCutoff", 5000 },
            { "ampA", 0.001f }, { "ampD", 0.8f }, { "ampS", 0.0f }, { "ampR", 0.6f }, { "ampVel", 0.9f },
            { "revOn", on }, { "revSize", 0.6f }, { "revMix", 0.25f } } },

        { "Harp Pluck", "Plucks", {
            { "oscA_wave", W::Triangle },
            { "oscB_on", on }, { "oscB_wave", W::Hollow }, { "oscB_oct", 1 }, { "oscB_level", 0.3f },
            { "fltCutoff", 1500 }, { "fltEnv", 0.5f }, { "modD", 0.5f }, { "modS", 0.0f },
            { "ampD", 1.5f }, { "ampS", 0.0f }, { "ampR", 1.0f },
            { "choOn", on }, { "choMix", 0.2f },
            { "revOn", on }, { "revMix", 0.3f } } },

        //=================================================================== Bells
        { "Crystal Bell", "Bells", {
            { "oscA_wave", W::Glass },
            { "oscB_on", on }, { "oscB_wave", W::Sine }, { "oscB_oct", 1 }, { "oscB_semi", 7 }, { "oscB_level", 0.3f },
            { "ampA", 0.001f }, { "ampD", 4.0f }, { "ampS", 0.0f }, { "ampR", 3.0f },
            { "dlyOn", on }, { "dlyDiv", D::QuarterDot }, { "dlyFb", 0.3f }, { "dlyMix", 0.2f },
            { "revOn", on }, { "revSize", 0.85f }, { "revMix", 0.4f } } },

        { "Music Box", "Bells", {
            { "oscA_wave", W::Sine }, { "oscA_oct", 1 },
            { "oscB_on", on }, { "oscB_wave", W::Glass }, { "oscB_oct", 2 }, { "oscB_level", 0.25f },
            { "ampD", 1.5f }, { "ampS", 0.0f }, { "ampR", 1.5f },
            { "revOn", on }, { "revSize", 0.7f }, { "revMix", 0.35f } } },

        //========================================================= Strings & Brass
        { "String Ensemble", "Strings & Brass", {
            { "oscA_wave", W::Saw }, { "oscA_unison", 6 }, { "oscA_detune", 0.3f }, { "oscA_spread", 0.9f },
            { "oscB_on", on }, { "oscB_wave", W::Saw }, { "oscB_oct", 1 }, { "oscB_unison", 3 }, { "oscB_level", 0.3f },
            { "fltCutoff", 3500 }, { "fltReso", 0.05f },
            { "ampA", 0.4f }, { "ampD", 1.0f }, { "ampS", 0.9f }, { "ampR", 1.0f },
            { "lfo1Shape", L::Sine }, { "lfo1Rate", 5.0f },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Vibrato }, { "m1Amt", 0.03f },
            { "choOn", on }, { "choRate", 0.5f }, { "choDepth", 0.5f }, { "choMix", 0.5f },
            { "revOn", on }, { "revSize", 0.8f }, { "revMix", 0.35f } } },

        { "Brass Section", "Strings & Brass", {
            { "oscA_wave", W::Saw }, { "oscA_unison", 3 }, { "oscA_detune", 0.2f },
            { "oscB_on", on }, { "oscB_wave", W::Saw }, { "oscB_fine", 6 }, { "oscB_level", 0.6f },
            { "fltMode", F::LP24 }, { "fltCutoff", 800 }, { "fltReso", 0.15f }, { "fltEnv", 0.5f },
            { "modA", 0.08f }, { "modD", 0.5f }, { "modS", 0.5f },
            { "ampA", 0.05f }, { "ampD", 0.3f }, { "ampS", 0.85f }, { "ampR", 0.3f },
            { "m1Src", S::Velocity }, { "m1Dst", T::Cutoff }, { "m1Amt", 0.2f },
            { "revOn", on }, { "revSize", 0.6f }, { "revMix", 0.2f } } },

        //==================================================================== Arps
        { "Pulse Arp", "Arps", {
            { "arpOn", on }, { "arpMode", ArpMode::UpDown }, { "arpRate", ArpRate::Sixteenth }, { "arpOct", 2 }, { "arpGate", 0.5f },
            { "oscA_wave", W::Pulse },
            { "oscB_on", on }, { "oscB_wave", W::Saw }, { "oscB_fine", 7 }, { "oscB_level", 0.4f },
            { "fltMode", F::LP24 }, { "fltCutoff", 1200 }, { "fltReso", 0.35f }, { "fltEnv", 0.4f },
            { "modD", 0.2f }, { "modS", 0.0f },
            { "ampD", 0.25f }, { "ampS", 0.2f }, { "ampR", 0.15f },
            { "lfo1Shape", L::Sine }, { "lfo1Sync", on }, { "lfo1Div", D::Bars2 },
            { "m1Src", S::Lfo1 }, { "m1Dst", T::Cutoff }, { "m1Amt", 0.2f },
            { "dlyOn", on }, { "dlyDiv", D::EighthDot }, { "dlyFb", 0.4f }, { "dlyMix", 0.25f }, { "dlyPing", on },
            { "revOn", on }, { "revSize", 0.5f }, { "revMix", 0.2f } } },

        { "Crystal Arp", "Arps", {
            { "arpOn", on }, { "arpMode", ArpMode::Up }, { "arpRate", ArpRate::Sixteenth }, { "arpOct", 3 }, { "arpGate", 0.6f },
            { "oscA_wave", W::Glass },
            { "oscB_on", on }, { "oscB_wave", W::Sine }, { "oscB_oct", 1 }, { "oscB_level", 0.4f },
            { "ampD", 0.6f }, { "ampS", 0.0f }, { "ampR", 0.5f },
            { "dlyOn", on }, { "dlyDiv", D::EighthTrip }, { "dlyFb", 0.4f }, { "dlyMix", 0.3f },
            { "revOn", on }, { "revSize", 0.8f }, { "revMix", 0.35f } } },

        { "Random Bleeps", "Arps", {
            { "master", 0 },
            { "arpOn", on }, { "arpMode", ArpMode::Random }, { "arpRate", ArpRate::Sixteenth }, { "arpOct", 3 }, { "arpGate", 0.3f },
            { "oscA_wave", W::Digital },
            { "fltCutoff", 3000 }, { "fltReso", 0.4f },
            { "ampD", 0.15f }, { "ampS", 0.0f }, { "ampR", 0.1f },
            { "lfo2Shape", L::SampleHold }, { "lfo2Sync", on }, { "lfo2Div", D::Sixteenth },
            { "m1Src", S::Lfo2 }, { "m1Dst", T::OscAMorph }, { "m1Amt", 0.8f },
            { "m2Src", S::Lfo2 }, { "m2Dst", T::Cutoff }, { "m2Amt", 0.2f },
            { "dlyOn", on }, { "dlyDiv", D::SixteenthDot }, { "dlyFb", 0.5f }, { "dlyMix", 0.3f }, { "dlyPing", on } } },

        //====================================================================== FX
        { "Noise Riser", "FX", {
            { "master", -2 },
            { "oscA_wave", W::Saw }, { "oscA_unison", 5 }, { "oscA_detune", 0.6f }, { "oscA_level", 0.3f },
            { "noiseLevel", 0.7f },
            { "fltMode", F::LP24 }, { "fltCutoff", 200 }, { "fltReso", 0.4f }, { "fltEnv", 0.8f },
            { "modA", 8.0f }, { "modS", 1.0f }, { "modR", 2.0f },
            { "ampA", 0.5f }, { "ampS", 1.0f }, { "ampR", 2.0f },
            { "m1Src", S::ModEnv }, { "m1Dst", T::OscAPitch }, { "m1Amt", 0.5f },
            { "dlyOn", on }, { "dlyDiv", D::Eighth }, { "dlyFb", 0.5f }, { "dlyMix", 0.3f },
            { "revOn", on }, { "revSize", 0.9f }, { "revMix", 0.5f } } },

        { "Laser Zap", "FX", {
            { "oscA_wave", W::Saw },
            { "modA", 0.001f }, { "modD", 0.15f }, { "modS", 0.0f },
            { "m1Src", S::ModEnv }, { "m1Dst", T::Pitch }, { "m1Amt", 1.0f },
            { "ampD", 0.3f }, { "ampS", 0.0f }, { "ampR", 0.2f },
            { "dlyOn", on }, { "dlyDiv", D::Sixteenth }, { "dlyFb", 0.4f }, { "dlyMix", 0.3f } } },
    };
}
} // namespace

const std::vector<FactoryPreset>& getFactoryPresets()
{
    static const std::vector<FactoryPreset> presets = makeFactoryPresets();
    return presets;
}

//==============================================================================
void PresetManager::resetToDefaults()
{
    for (auto* p : apvts.processor.getParameters())
        if (auto* rp = dynamic_cast<RangedAudioParameter*> (p))
            rp->setValueNotifyingHost (rp->getDefaultValue());
}

void PresetManager::loadFactory (int index)
{
    const auto& presets = getFactoryPresets();
    if (! isPositiveAndBelow (index, (int) presets.size()))
        return;

    resetToDefaults();

    for (const auto& [id, value] : presets[(size_t) index].values)
    {
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (value));
        else
            jassertfalse; // unknown parameter id in preset table
    }

    currentFactory = index;
    setCurrentName (presets[(size_t) index].name);
}

File PresetManager::getUserPresetFolder()
{
    return File::getSpecialLocation (File::userDocumentsDirectory).getChildFile ("Stratus").getChildFile ("Presets");
}

StringArray PresetManager::getUserPresetNames() const
{
    StringArray names;
    for (const auto& f : getUserPresetFolder().findChildFiles (File::findFiles, false, "*.stratus"))
        names.add (f.getFileNameWithoutExtension());
    names.sortNatural();
    return names;
}

bool PresetManager::saveUser (const String& name)
{
    const auto safeName = File::createLegalFileName (name.trim());
    if (safeName.isEmpty())
        return false;

    auto folder = getUserPresetFolder();
    if (! folder.createDirectory())
        return false;

    setCurrentName (safeName);
    currentFactory = -1;

    const auto xml = apvts.copyState().createXml();
    return xml != nullptr && xml->writeTo (folder.getChildFile (safeName + ".stratus"));
}

bool PresetManager::loadUser (const String& name)
{
    const auto file = getUserPresetFolder().getChildFile (name + ".stratus");
    const auto xml = parseXML (file);
    if (xml == nullptr || ! xml->hasTagName (apvts.state.getType()))
        return false;

    apvts.replaceState (ValueTree::fromXml (*xml));
    currentFactory = -1;
    setCurrentName (name);
    return true;
}

void PresetManager::syncIndexFromName()
{
    currentFactory = -1;
    const auto name = getCurrentName();
    const auto& presets = getFactoryPresets();
    for (int i = 0; i < (int) presets.size(); ++i)
        if (presets[(size_t) i].name == name)
            currentFactory = i;
}

String PresetManager::getCurrentName() const
{
    return apvts.state.getProperty ("presetName", "Init").toString();
}

void PresetManager::setCurrentName (const String& name)
{
    apvts.state.setProperty ("presetName", name, nullptr);
}
} // namespace stratus
