#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

namespace stratus
{
namespace Wave       { enum { Sine, Triangle, Saw, Square, Pulse, Organ, Glass, Vocal, Digital, Hollow, Count }; }
namespace FilterMode { enum { LP12, LP24, HP, BP, Notch }; }
namespace LfoShape   { enum { Sine, Triangle, SawUp, SawDown, Square, SampleHold, SmoothRandom }; }
namespace Div        { enum { Bars4, Bars2, Bar1, Half, QuarterDot, Quarter, QuarterTrip, EighthDot, Eighth,
                              EighthTrip, SixteenthDot, Sixteenth, SixteenthTrip, ThirtySecond }; }
namespace ArpRate    { enum { Quarter, Eighth, EighthTrip, Sixteenth, SixteenthTrip, ThirtySecond }; }
namespace ArpMode    { enum { Up, Down, UpDown, Random, AsPlayed }; }
namespace VoiceMode  { enum { Poly, Mono, Legato }; }
namespace ModSrc     { enum { None, Lfo1, Lfo2, ModEnv, AmpEnv, Velocity, ModWheel, Aftertouch, Key, Random, Count }; }
namespace ModDst     { enum { None, Pitch, OscAPitch, OscBPitch, Vibrato, OscAMorph, OscBMorph, OscALevel, OscBLevel,
                              NoiseLevel, Detune, Cutoff, Resonance, Amp, Pan, Count }; }

constexpr int numModSlots = 8;
constexpr int maxVoices   = 16;
constexpr int maxUnison   = 7;

juce::StringArray waveNames();
juce::StringArray filterModeNames();
juce::StringArray lfoShapeNames();
juce::StringArray divisionNames();
juce::StringArray arpRateNames();
juce::StringArray arpModeNames();
juce::StringArray voiceModeNames();
juce::StringArray subOctaveNames();
juce::StringArray modSourceNames();
juce::StringArray modDestNames();

double divisionBeats (int division);
double arpRateBeats (int rate);

juce::String oscId (int osc, const char* suffix);   // "oscA_wave"
juce::String lfoId (int lfo, const char* suffix);   // "lfo1Rate"
juce::String modId (int slot, const char* suffix);  // "m1Src"

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
} // namespace stratus
