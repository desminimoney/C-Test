#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include <atomic>

#include "Parameters.h"
#include "Wavetable.h"
#include "SynthEngine.h"
#include "Modulators.h"
#include "Arpeggiator.h"
#include "Effects.h"
#include "Presets.h"

class StratusAudioProcessor : public juce::AudioProcessor
{
public:
    StratusAudioProcessor();
    ~StratusAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Stratus"; }
    bool acceptsMidi() const override  { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 3.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    /** Loads a factory preset unconditionally (used by the UI). */
    void loadFactoryPreset (int index);

    const stratus::WavetableBank& getDisplayBank() const noexcept { return displayBank; }
    int getActiveVoiceCount() const noexcept { return activeVoices.load (std::memory_order_relaxed); }

    static constexpr int scopeSize = 4096;
    void copyScope (float* dest, int numSamples) const noexcept;

    juce::AudioProcessorValueTreeState apvts;
    stratus::PresetManager presetManager;
    juce::MidiKeyboardState keyboardState;

private:
    struct ParamRef
    {
        std::atomic<float>* ptr = nullptr;
        float f() const noexcept { return ptr->load (std::memory_order_relaxed); }
        int   i() const noexcept { return (int) std::lround (f()); }
        bool  b() const noexcept { return f() >= 0.5f; }
    };

    struct OscRefs { ParamRef on, wave, morph, oct, semi, fine, level, pan, unison, detune, spread; };
    struct LfoRefs { ParamRef shape, rate, sync, div; };
    struct ModRefs { ParamRef src, dst, amt; };

    struct Refs
    {
        ParamRef master, voiceMode, polyphony, glide, bendRange;
        std::array<OscRefs, 2> osc;
        ParamRef subLevel, subOct, noise;
        ParamRef fltMode, cutoff, reso, drive, fltEnv, fltKey;
        ParamRef ampA, ampD, ampS, ampR, ampVel, modA, modD, modS, modR;
        std::array<LfoRefs, 2> lfo;
        std::array<ModRefs, stratus::numModSlots> mod;
        ParamRef arpOn, arpMode, arpRate, arpOct, arpGate;
        ParamRef distOn, distDrive, distMix;
        ParamRef choOn, choRate, choDepth, choMix;
        ParamRef dlyOn, dlyDiv, dlyFb, dlyMix, dlyPing;
        ParamRef revOn, revSize, revDamp, revWidth, revMix;
    };

    void bindParameters();
    void readParameters();

    Refs refs;
    stratus::SynthParams synthParams;
    stratus::FxParams fxParams;
    stratus::ArpSettings arpSettings;
    bool arpOn = false, lastArpOn = false;

    stratus::WavetableBank bank, displayBank;
    stratus::SynthEngine engine;
    std::array<stratus::LFO, 2> lfos;
    stratus::Arpeggiator arp;
    stratus::FxChain fx;

    std::array<std::vector<float>, 2> lfoBuffers;
    juce::SmoothedValue<float> masterGain;
    double currentSampleRate = 44100.0;

    std::array<std::atomic<float>, scopeSize> scope {};
    std::atomic<int> scopeWritePos { 0 };
    std::atomic<int> activeVoices { 0 };

    int currentProgram = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StratusAudioProcessor)
};
