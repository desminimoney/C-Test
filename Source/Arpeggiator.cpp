#include "Arpeggiator.h"
#include <algorithm>

namespace stratus
{
void Arpeggiator::prepare (double sr)
{
    sampleRate = sr;
    held.reserve (128);
    pattern.reserve (128 * 4);
    output.ensureSize (2048);
    reset();
}

void Arpeggiator::reset()
{
    held.clear();
    running = false;
    currentNote = -1;
    stepIndex = 0;
    samplesToNextStep = 0.0;
    samplesToNoteOff = -1.0;
}

void Arpeggiator::advance (double samples) noexcept
{
    if (! running)
        return;
    samplesToNextStep -= samples;
    if (samplesToNoteOff >= 0.0)
        samplesToNoteOff -= samples;
}

int Arpeggiator::nextNote (const ArpSettings& s, float& velocity)
{
    if (held.empty())
        return -1;

    pattern.clear();
    const int octaves = juce::jlimit (1, 4, s.octaves);

    std::vector<HeldNote>::size_type baseCount = held.size();
    for (int o = 0; o < octaves; ++o)
        for (std::size_t i = 0; i < baseCount; ++i)
        {
            const int n = held[i].note + 12 * o;
            if (n <= 127 && pattern.size() < pattern.capacity())
                pattern.push_back ({ n, held[i].velocity });
        }

    if (s.mode != ArpMode::AsPlayed)
        std::sort (pattern.begin(), pattern.end(), [] (const HeldNote& a, const HeldNote& b) { return a.note < b.note; });

    const int size = (int) pattern.size();
    if (size == 0)
        return -1;

    int index = 0;
    switch (s.mode)
    {
        case ArpMode::Down:
            index = size - 1 - (stepIndex % size);
            break;
        case ArpMode::UpDown:
            if (size > 1)
            {
                const int period = 2 * size - 2;
                const int t = stepIndex % period;
                index = t < size ? t : period - t;
            }
            break;
        case ArpMode::Random:
            index = rng.nextInt (size);
            break;
        case ArpMode::Up:
        case ArpMode::AsPlayed:
        default:
            index = stepIndex % size;
            break;
    }

    ++stepIndex;
    velocity = pattern[(size_t) index].velocity;
    return pattern[(size_t) index].note;
}

void Arpeggiator::process (juce::MidiBuffer& midi, int numSamples, double bpm, const ArpSettings& s)
{
    output.clear();

    const double stepLength = std::max (1.0, 60.0 / std::max (bpm, 20.0) * arpRateBeats (s.rate) * sampleRate);
    const double gateLength = std::max (1.0, (double) s.gate * stepLength);
    const auto clampPos = [numSamples] (double pos) { return juce::jlimit (0, std::max (0, numSamples - 1), (int) pos); };

    double pos = 0.0;
    auto it = midi.cbegin();
    const auto end = midi.cend();

    for (;;)
    {
        const bool hasEvent = it != end;
        const double eventPos = hasEvent ? (double) juce::jlimit (0, numSamples, (*it).samplePosition) : (double) numSamples;

        // Emit any arp steps / note-offs that fall before the next incoming event.
        while (running)
        {
            const double tStep = pos + samplesToNextStep;
            const double tOff = samplesToNoteOff >= 0.0 ? pos + samplesToNoteOff : 1.0e30;
            const double t = std::min (tStep, tOff);
            if (t >= eventPos)
                break;

            advance (t - pos);
            pos = t;
            const int sp = clampPos (pos);

            if (tOff <= tStep)
            {
                if (currentNote >= 0)
                    output.addEvent (juce::MidiMessage::noteOff (1, currentNote), sp);
                currentNote = -1;
                samplesToNoteOff = -1.0;
            }
            else
            {
                if (currentNote >= 0)
                    output.addEvent (juce::MidiMessage::noteOff (1, currentNote), sp);
                currentNote = -1;

                float velocity = 1.0f;
                const int n = nextNote (s, velocity);
                if (n >= 0)
                {
                    output.addEvent (juce::MidiMessage::noteOn (1, n, velocity), sp);
                    currentNote = n;
                    samplesToNoteOff = gateLength;
                }
                samplesToNextStep += stepLength;
            }
        }

        advance (eventPos - pos);
        pos = eventPos;

        if (! hasEvent)
            break;

        const auto msg = (*it).getMessage();
        const int sp = clampPos (pos);

        if (msg.isNoteOn())
        {
            const int note = msg.getNoteNumber();
            const bool alreadyHeld = std::any_of (held.begin(), held.end(), [note] (const HeldNote& h) { return h.note == note; });
            if (! alreadyHeld && held.size() < held.capacity())
                held.push_back ({ note, msg.getFloatVelocity() });

            if (! running)
            {
                running = true;
                stepIndex = 0;
                samplesToNextStep = 0.0;
                samplesToNoteOff = -1.0;
            }
        }
        else if (msg.isNoteOff())
        {
            const int note = msg.getNoteNumber();
            held.erase (std::remove_if (held.begin(), held.end(), [note] (const HeldNote& h) { return h.note == note; }), held.end());

            if (held.empty())
            {
                if (currentNote >= 0)
                    output.addEvent (juce::MidiMessage::noteOff (1, currentNote), sp);
                currentNote = -1;
                running = false;
                samplesToNoteOff = -1.0;
            }
        }
        else if (msg.isSustainPedalOn() || msg.isSustainPedalOff())
        {
            // Sustain is ignored while the arp runs, otherwise arp notes would pile up.
        }
        else
        {
            output.addEvent (msg, sp);
        }

        ++it;
    }

    midi.swapWith (output);
}
} // namespace stratus
