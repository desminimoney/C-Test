#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <array>
#include "Parameters.h"
#include "Wavetable.h"

namespace stratus
{
struct OscParams
{
    bool on = true;
    int wave = Wave::Saw;
    float morph = 0.0f;
    int octave = 0, semi = 0;
    float fine = 0.0f, level = 0.8f, pan = 0.0f;
    int unison = 1;
    float detune = 0.25f, spread = 0.6f;
};

struct ModSlot { int src = 0, dst = 0; float amount = 0.0f; };

/** Snapshot of all sound parameters, taken once per audio block. */
struct SynthParams
{
    std::array<OscParams, 2> osc;
    float subLevel = 0.0f;
    int subOctave = 0;
    float noiseLevel = 0.0f;

    int filterMode = FilterMode::LP12;
    float cutoff = 12000.0f, resonance = 0.1f, drive = 0.0f, envAmount = 0.0f, keyTrack = 0.0f;

    juce::ADSR::Parameters ampEnv { 0.005f, 0.3f, 0.8f, 0.25f };
    juce::ADSR::Parameters modEnv { 0.005f, 0.5f, 0.0f, 0.3f };
    float ampVelocity = 0.5f;

    std::array<ModSlot, numModSlots> mods;

    int voiceMode = VoiceMode::Poly;
    int polyphony = maxVoices;
    float glide = 0.0f;
    int bendRange = 2;
};

struct RenderContext
{
    const SynthParams* params = nullptr;
    const WavetableBank* bank = nullptr;
    const float* lfo[2] { nullptr, nullptr };
    float modWheel = 0.0f, aftertouch = 0.0f, pitchBend = 0.0f;
    double sampleRate = 44100.0;
};

/** Stereo state-variable filter (topology-preserving transform). */
class StereoSVF
{
public:
    void reset() noexcept { for (auto& s : state) s = {}; }
    void setCoefficients (float cutoffHz, float resonance, double sampleRate) noexcept;
    float process (float x, int channel, int mode) noexcept;

private:
    struct State { float ic1 = 0.0f, ic2 = 0.0f; };
    std::array<State, 4> state;
    float k = 2.0f, a1 = 0.0f, a2 = 0.0f, a3 = 0.0f;   // resonant stage
    float b1 = 0.0f, b2 = 0.0f, b3 = 0.0f;             // second (Butterworth) stage for 24 dB
};

class Voice
{
public:
    void prepare (double sampleRate);

    void start (int midiNote, float velocity, float fromPitch, const SynthParams& p);
    void glideTo (int midiNote) noexcept;   // legato: change pitch without retriggering
    void release() noexcept;
    void kill() noexcept;

    bool isActive() const noexcept         { return active; }
    int getNote() const noexcept           { return note; }
    float getCurrentPitch() const noexcept { return currentPitch; }

    void render (float* outL, float* outR, int startSample, int numSamples, const RenderContext& ctx) noexcept;

    bool keyDown = false;
    bool sustained = false;
    juce::uint32 age = 0;

private:
    static constexpr int controlInterval = 16;

    bool active = false;
    int note = -1;
    float velocity = 1.0f, randomValue = 0.0f;
    float currentPitch = 60.0f, targetPitch = 60.0f;
    float ampEnvValue = 0.0f, modEnvValue = 0.0f;

    std::array<std::array<float, maxUnison>, 2> phase {};
    float subPhase = 0.0f;

    juce::ADSR ampEnv, modEnv;
    StereoSVF filter;
    juce::Random rng;
};
} // namespace stratus
