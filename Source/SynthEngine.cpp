#include "SynthEngine.h"
#include <algorithm>

namespace stratus
{
void SynthEngine::prepare (double sampleRate)
{
    for (auto& v : voices)
        v.prepare (sampleRate);

    monoStack.clear();
    monoStack.reserve (128);
    sustainDown = false;
    lastPitch = -1.0f;
}

void SynthEngine::handleMidi (const juce::MidiMessage& m, const SynthParams& p)
{
    if (p.voiceMode != lastMode)
    {
        if (lastMode >= 0)
            releaseAll();
        lastMode = p.voiceMode;
    }

    if (m.isNoteOn())
        noteOn (m.getNoteNumber(), m.getFloatVelocity(), p);
    else if (m.isNoteOff())
        noteOff (m.getNoteNumber(), p);
    else if (m.isSustainPedalOn())
        setSustain (true);
    else if (m.isSustainPedalOff())
        setSustain (false);
    else if (m.isAllSoundOff())
        killAll();
    else if (m.isAllNotesOff())
        releaseAll();
    else if (m.isController() && m.getControllerNumber() == 1)
        modWheel = (float) m.getControllerValue() / 127.0f;
    else if (m.isPitchWheel())
        pitchBend = juce::jlimit (-1.0f, 1.0f, (float) (m.getPitchWheelValue() - 8192) / 8192.0f);
    else if (m.isChannelPressure())
        aftertouch = (float) m.getChannelPressureValue() / 127.0f;
}

float SynthEngine::glideStart (int note, const SynthParams& p) const noexcept
{
    return (p.glide > 0.0005f && lastPitch >= 0.0f) ? lastPitch : (float) note;
}

void SynthEngine::noteOn (int note, float velocity, const SynthParams& p)
{
    lastVelocity = velocity;

    if (p.voiceMode == VoiceMode::Poly)
    {
        const int limit = juce::jlimit (1, maxVoices, p.polyphony);
        Voice* target = nullptr;

        // 1. Same note still ringing: retrigger it.
        for (int i = 0; i < limit && target == nullptr; ++i)
            if (voices[(size_t) i].isActive() && voices[(size_t) i].getNote() == note)
                target = &voices[(size_t) i];

        // 2. A free voice.
        for (int i = 0; i < limit && target == nullptr; ++i)
            if (! voices[(size_t) i].isActive())
                target = &voices[(size_t) i];

        // 3. Steal: oldest released voice first, otherwise the oldest voice.
        if (target == nullptr)
        {
            Voice* oldestReleased = nullptr;
            Voice* oldest = nullptr;
            for (int i = 0; i < limit; ++i)
            {
                auto& v = voices[(size_t) i];
                if (oldest == nullptr || v.age < oldest->age)
                    oldest = &v;
                if (! v.keyDown && ! v.sustained && (oldestReleased == nullptr || v.age < oldestReleased->age))
                    oldestReleased = &v;
            }
            target = oldestReleased != nullptr ? oldestReleased : oldest;
        }

        target->start (note, velocity, glideStart (note, p), p);
        target->age = ++ageCounter;
        lastPitch = (float) note;
        return;
    }

    // Mono / Legato
    monoStack.erase (std::remove (monoStack.begin(), monoStack.end(), note), monoStack.end());
    if (monoStack.size() < monoStack.capacity())
        monoStack.push_back (note);

    auto& v = voices[0];
    const bool legato = p.voiceMode == VoiceMode::Legato && v.isActive() && v.keyDown;

    if (legato)
    {
        v.glideTo (note);
    }
    else
    {
        float from = (float) note;
        if (p.glide > 0.0005f)
            from = v.isActive() ? v.getCurrentPitch() : glideStart (note, p);
        v.start (note, velocity, from, p);
    }

    v.age = ++ageCounter;
    lastPitch = (float) note;
}

void SynthEngine::noteOff (int note, const SynthParams& p)
{
    if (p.voiceMode == VoiceMode::Poly)
    {
        for (auto& v : voices)
        {
            if (v.isActive() && v.getNote() == note && v.keyDown)
            {
                if (sustainDown)
                {
                    v.keyDown = false;
                    v.sustained = true;
                }
                else
                {
                    v.release();
                }
            }
        }
        return;
    }

    monoStack.erase (std::remove (monoStack.begin(), monoStack.end(), note), monoStack.end());

    auto& v = voices[0];
    if (! v.isActive() || v.getNote() != note)
        return;

    if (! monoStack.empty())
    {
        const int next = monoStack.back();
        if (p.voiceMode == VoiceMode::Legato)
            v.glideTo (next);
        else
            v.start (next, lastVelocity, p.glide > 0.0005f ? v.getCurrentPitch() : (float) next, p);
        lastPitch = (float) next;
    }
    else if (sustainDown)
    {
        v.keyDown = false;
        v.sustained = true;
    }
    else
    {
        v.release();
    }
}

void SynthEngine::setSustain (bool down) noexcept
{
    sustainDown = down;
    if (down)
        return;

    for (auto& v : voices)
        if (v.isActive() && v.sustained && ! v.keyDown)
            v.release();
}

void SynthEngine::releaseAll() noexcept
{
    for (auto& v : voices)
        if (v.isActive())
            v.release();
    monoStack.clear();
}

void SynthEngine::killAll() noexcept
{
    for (auto& v : voices)
        v.kill();
    monoStack.clear();
}

int SynthEngine::getActiveVoiceCount() const noexcept
{
    int n = 0;
    for (const auto& v : voices)
        n += v.isActive() ? 1 : 0;
    return n;
}

void SynthEngine::render (float* outL, float* outR, int startSample, int numSamples, RenderContext& ctx) noexcept
{
    ctx.modWheel = modWheel;
    ctx.aftertouch = aftertouch;
    ctx.pitchBend = pitchBend;

    for (auto& v : voices)
        v.render (outL, outR, startSample, numSamples, ctx);
}
} // namespace stratus
