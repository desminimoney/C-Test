#include "Voice.h"
#include <cmath>

namespace stratus
{
//==============================================================================
void StereoSVF::setCoefficients (float cutoffHz, float resonance, double sampleRate) noexcept
{
    cutoffHz = juce::jlimit (16.0f, (float) (sampleRate * 0.45), cutoffHz);
    const float g = std::tan (juce::MathConstants<float>::pi * cutoffHz / (float) sampleRate);

    k = 2.0f - 1.96f * juce::jlimit (0.0f, 1.0f, resonance);
    a1 = 1.0f / (1.0f + g * (g + k));
    a2 = g * a1;
    a3 = g * a2;

    constexpr float kButterworth = 1.41421356f;
    b1 = 1.0f / (1.0f + g * (g + kButterworth));
    b2 = g * b1;
    b3 = g * b2;
}

float StereoSVF::process (float x, int channel, int mode) noexcept
{
    auto tick = [] (State& s, float v0, float A1, float A2, float A3, float& band) noexcept
    {
        const float v3 = v0 - s.ic2;
        const float v1 = A1 * s.ic1 + A2 * v3;
        const float v2 = s.ic2 + A2 * s.ic1 + A3 * v3;
        s.ic1 = 2.0f * v1 - s.ic1;
        s.ic2 = 2.0f * v2 - s.ic2;
        band = v1;
        return v2;
    };

    float band = 0.0f;
    auto& s0 = state[(size_t) channel * 2];

    switch (mode)
    {
        case FilterMode::LP24:
        {
            const float low = tick (s0, x, a1, a2, a3, band);
            float band2 = 0.0f;
            return tick (state[(size_t) channel * 2 + 1], low, b1, b2, b3, band2);
        }
        case FilterMode::HP:
        {
            const float low = tick (s0, x, a1, a2, a3, band);
            return x - k * band - low;
        }
        case FilterMode::BP:
            tick (s0, x, a1, a2, a3, band);
            return band * k;
        case FilterMode::Notch:
            tick (s0, x, a1, a2, a3, band);
            return x - k * band;
        case FilterMode::LP12:
        default:
            return tick (s0, x, a1, a2, a3, band);
    }
}

//==============================================================================
void Voice::prepare (double sampleRate)
{
    ampEnv.setSampleRate (sampleRate);
    modEnv.setSampleRate (sampleRate);
    kill();
}

void Voice::start (int midiNote, float vel, float fromPitch, const SynthParams& p)
{
    const bool wasActive = active;

    note = midiNote;
    targetPitch = (float) midiNote;
    currentPitch = fromPitch;
    velocity = vel;
    randomValue = rng.nextFloat() * 2.0f - 1.0f;

    if (! wasActive)
    {
        filter.reset();
        ampEnv.reset();
        modEnv.reset();
        subPhase = 0.0f;

        for (int o = 0; o < 2; ++o)
        {
            const bool randomPhase = p.osc[(size_t) o].unison > 1;
            for (auto& ph : phase[(size_t) o])
                ph = randomPhase ? rng.nextFloat() : 0.0f;
        }
    }

    ampEnv.setParameters (p.ampEnv);
    modEnv.setParameters (p.modEnv);
    ampEnv.noteOn();
    modEnv.noteOn();

    active = true;
    keyDown = true;
    sustained = false;
}

void Voice::glideTo (int midiNote) noexcept
{
    note = midiNote;
    targetPitch = (float) midiNote;
    keyDown = true;
    sustained = false;
}

void Voice::release() noexcept
{
    ampEnv.noteOff();
    modEnv.noteOff();
    keyDown = false;
    sustained = false;
}

void Voice::kill() noexcept
{
    ampEnv.reset();
    modEnv.reset();
    active = false;
    keyDown = false;
    sustained = false;
    note = -1;
}

void Voice::render (float* outL, float* outR, int startSample, int numSamples, const RenderContext& ctx) noexcept
{
    if (! active)
        return;

    const auto& p = *ctx.params;
    const auto& bank = *ctx.bank;
    const float sr = (float) ctx.sampleRate;
    constexpr float quarterPi = juce::MathConstants<float>::pi * 0.25f;

    ampEnv.setParameters (p.ampEnv);
    modEnv.setParameters (p.modEnv);

    // Per-chunk control values
    std::array<int, 2> unison {};
    std::array<bool, 2> oscOn {};
    std::array<float, 2> wavePos {};
    std::array<int, 2> mip {};
    std::array<std::array<float, maxUnison>, 2> inc {}, gainL {}, gainR {};

    for (int done = 0; done < numSamples;)
    {
        const int n = std::min (controlInterval, numSamples - done);
        const int idx = startSample + done;

        // Glide (exponential portamento)
        if (p.glide > 0.0005f)
        {
            const float tau = p.glide / 3.0f;
            const float coeff = 1.0f - std::exp (-(float) n / (tau * sr));
            currentPitch += (targetPitch - currentPitch) * coeff;
        }
        else
        {
            currentPitch = targetPitch;
        }

        // Modulation matrix
        float src[ModSrc::Count] {};
        src[ModSrc::Lfo1]       = ctx.lfo[0] != nullptr ? ctx.lfo[0][idx] : 0.0f;
        src[ModSrc::Lfo2]       = ctx.lfo[1] != nullptr ? ctx.lfo[1][idx] : 0.0f;
        src[ModSrc::ModEnv]     = modEnvValue;
        src[ModSrc::AmpEnv]     = ampEnvValue;
        src[ModSrc::Velocity]   = velocity;
        src[ModSrc::ModWheel]   = ctx.modWheel;
        src[ModSrc::Aftertouch] = ctx.aftertouch;
        src[ModSrc::Key]        = ((float) note - 60.0f) / 60.0f;
        src[ModSrc::Random]     = randomValue;

        float dst[ModDst::Count] {};
        for (const auto& m : p.mods)
            if (m.src > 0 && m.src < ModSrc::Count && m.dst > 0 && m.dst < ModDst::Count)
                dst[m.dst] += src[m.src] * m.amount;

        const float basePitch = currentPitch + ctx.pitchBend * (float) p.bendRange
                              + dst[ModDst::Pitch] * 24.0f + dst[ModDst::Vibrato];

        // Oscillators
        for (int o = 0; o < 2; ++o)
        {
            const auto& op = p.osc[(size_t) o];
            const float level = juce::jlimit (0.0f, 1.0f, op.level + dst[o == 0 ? ModDst::OscALevel : ModDst::OscBLevel]);
            oscOn[(size_t) o] = op.on && level > 0.0001f;
            if (! oscOn[(size_t) o])
                continue;

            const float pitch = basePitch + (float) (op.octave * 12 + op.semi) + op.fine * 0.01f
                              + dst[o == 0 ? ModDst::OscAPitch : ModDst::OscBPitch] * 24.0f;
            const float freq = 440.0f * std::exp2 ((pitch - 69.0f) / 12.0f);

            wavePos[(size_t) o] = juce::jlimit (0.0f, (float) (Wave::Count - 1),
                                                (float) op.wave + op.morph + dst[o == 0 ? ModDst::OscAMorph : ModDst::OscBMorph]);

            const int u = juce::jlimit (1, maxUnison, op.unison);
            unison[(size_t) o] = u;

            const float det = juce::jlimit (0.0f, 1.0f, op.detune + dst[ModDst::Detune]);
            const float detuneCents = det * std::sqrt (det) * 50.0f;
            mip[(size_t) o] = bank.levelForFrequency (freq * std::exp2 (detuneCents / 1200.0f));

            const float voiceGain = level / std::sqrt ((float) u);
            for (int k = 0; k < u; ++k)
            {
                const float pos = u == 1 ? 0.0f : -1.0f + 2.0f * (float) k / (float) (u - 1);
                inc[(size_t) o][(size_t) k] = freq * std::exp2 (pos * detuneCents / 1200.0f) / sr;

                const float pan = juce::jlimit (-1.0f, 1.0f, op.pan + pos * op.spread);
                const float angle = (pan + 1.0f) * quarterPi;
                gainL[(size_t) o][(size_t) k] = std::cos (angle) * voiceGain;
                gainR[(size_t) o][(size_t) k] = std::sin (angle) * voiceGain;
            }
        }

        // Sub + noise
        const float subInc = 440.0f * std::exp2 ((basePitch - 12.0f * (float) (p.subOctave + 1) - 69.0f) / 12.0f) / sr;
        const float subLevel = p.subLevel * 0.707f;
        const float noiseLevel = juce::jlimit (0.0f, 1.0f, p.noiseLevel + dst[ModDst::NoiseLevel]) * 0.5f;
        const float* sineTable = bank.table (Wave::Sine, 0);

        // Filter
        const float cutoffSemis = p.envAmount * modEnvValue * 72.0f
                                + p.keyTrack * (currentPitch - 60.0f)
                                + dst[ModDst::Cutoff] * 48.0f;
        filter.setCoefficients (p.cutoff * std::exp2 (cutoffSemis / 12.0f),
                                p.resonance + dst[ModDst::Resonance], ctx.sampleRate);
        const int filterMode = p.filterMode;
        const bool useDrive = p.drive > 0.001f;
        const float driveGain = 1.0f + p.drive * 8.0f;
        const float driveMakeup = 1.0f / (1.0f + p.drive * 2.0f);

        // Amp + pan
        const float velGain = 1.0f - p.ampVelocity + p.ampVelocity * velocity;
        const float outGain = 0.5f * velGain * juce::jlimit (0.0f, 2.0f, 1.0f + dst[ModDst::Amp]);
        const float pan = juce::jlimit (-1.0f, 1.0f, dst[ModDst::Pan]);
        const float panL = std::cos ((pan + 1.0f) * quarterPi) * 1.41421356f;
        const float panR = std::sin ((pan + 1.0f) * quarterPi) * 1.41421356f;

        float env = ampEnvValue;
        for (int i = 0; i < n; ++i)
        {
            float l = 0.0f, r = 0.0f;

            for (int o = 0; o < 2; ++o)
            {
                if (! oscOn[(size_t) o])
                    continue;

                auto& ph = phase[(size_t) o];
                const auto& in = inc[(size_t) o];
                const auto& gl = gainL[(size_t) o];
                const auto& gr = gainR[(size_t) o];
                const float wp = wavePos[(size_t) o];
                const int lv = mip[(size_t) o];

                for (int k = 0; k < unison[(size_t) o]; ++k)
                {
                    const float s = bank.read (wp, lv, ph[(size_t) k]);
                    ph[(size_t) k] += in[(size_t) k];
                    if (ph[(size_t) k] >= 1.0f) ph[(size_t) k] -= 1.0f;
                    l += s * gl[(size_t) k];
                    r += s * gr[(size_t) k];
                }
            }

            if (subLevel > 0.0f)
            {
                const float fi = subPhase * (float) WavetableBank::tableSize;
                const int i0 = (int) fi;
                const float s = (sineTable[i0] + (fi - (float) i0) * (sineTable[i0 + 1] - sineTable[i0])) * subLevel;
                subPhase += subInc;
                if (subPhase >= 1.0f) subPhase -= 1.0f;
                l += s;
                r += s;
            }

            if (noiseLevel > 0.0f)
            {
                const float s = (rng.nextFloat() * 2.0f - 1.0f) * noiseLevel;
                l += s;
                r += s;
            }

            if (useDrive)
            {
                l = std::tanh (l * driveGain) * driveMakeup;
                r = std::tanh (r * driveGain) * driveMakeup;
            }

            l = filter.process (l, 0, filterMode);
            r = filter.process (r, 1, filterMode);

            env = ampEnv.getNextSample();
            modEnvValue = modEnv.getNextSample();

            const float g = env * outGain;
            outL[idx + i] += l * g * panL;
            outR[idx + i] += r * g * panR;
        }
        ampEnvValue = env;

        if (! ampEnv.isActive())
        {
            kill();
            return;
        }

        done += n;
    }
}
} // namespace stratus
