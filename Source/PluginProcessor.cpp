#include "PluginProcessor.h"
#include "PluginEditor.h"

using namespace stratus;

StratusAudioProcessor::StratusAudioProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STRATUS", createParameterLayout()),
      presetManager (apvts)
{
    bindParameters();
    displayBank.build (48000.0);
    bank.build (44100.0);
}

void StratusAudioProcessor::bindParameters()
{
    auto r = [this] (const juce::String& id)
    {
        ParamRef ref;
        ref.ptr = apvts.getRawParameterValue (id);
        jassert (ref.ptr != nullptr);
        return ref;
    };

    refs.master = r ("master");
    refs.voiceMode = r ("voiceMode");
    refs.polyphony = r ("polyphony");
    refs.glide = r ("glide");
    refs.bendRange = r ("bendRange");

    for (int o = 0; o < 2; ++o)
    {
        auto& osc = refs.osc[(size_t) o];
        osc.on = r (oscId (o, "on"));
        osc.wave = r (oscId (o, "wave"));
        osc.morph = r (oscId (o, "morph"));
        osc.oct = r (oscId (o, "oct"));
        osc.semi = r (oscId (o, "semi"));
        osc.fine = r (oscId (o, "fine"));
        osc.level = r (oscId (o, "level"));
        osc.pan = r (oscId (o, "pan"));
        osc.unison = r (oscId (o, "unison"));
        osc.detune = r (oscId (o, "detune"));
        osc.spread = r (oscId (o, "spread"));
    }

    refs.subLevel = r ("subLevel");
    refs.subOct = r ("subOct");
    refs.noise = r ("noiseLevel");

    refs.fltMode = r ("fltMode");
    refs.cutoff = r ("fltCutoff");
    refs.reso = r ("fltReso");
    refs.drive = r ("fltDrive");
    refs.fltEnv = r ("fltEnv");
    refs.fltKey = r ("fltKey");

    refs.ampA = r ("ampA"); refs.ampD = r ("ampD"); refs.ampS = r ("ampS"); refs.ampR = r ("ampR");
    refs.ampVel = r ("ampVel");
    refs.modA = r ("modA"); refs.modD = r ("modD"); refs.modS = r ("modS"); refs.modR = r ("modR");

    for (int i = 0; i < 2; ++i)
    {
        auto& l = refs.lfo[(size_t) i];
        l.shape = r (lfoId (i, "Shape"));
        l.rate = r (lfoId (i, "Rate"));
        l.sync = r (lfoId (i, "Sync"));
        l.div = r (lfoId (i, "Div"));
    }

    for (int m = 0; m < numModSlots; ++m)
    {
        auto& slot = refs.mod[(size_t) m];
        slot.src = r (modId (m, "Src"));
        slot.dst = r (modId (m, "Dst"));
        slot.amt = r (modId (m, "Amt"));
    }

    refs.arpOn = r ("arpOn"); refs.arpMode = r ("arpMode"); refs.arpRate = r ("arpRate");
    refs.arpOct = r ("arpOct"); refs.arpGate = r ("arpGate");

    refs.distOn = r ("distOn"); refs.distDrive = r ("distDrive"); refs.distMix = r ("distMix");
    refs.choOn = r ("choOn"); refs.choRate = r ("choRate"); refs.choDepth = r ("choDepth"); refs.choMix = r ("choMix");
    refs.dlyOn = r ("dlyOn"); refs.dlyDiv = r ("dlyDiv"); refs.dlyFb = r ("dlyFb"); refs.dlyMix = r ("dlyMix"); refs.dlyPing = r ("dlyPing");
    refs.revOn = r ("revOn"); refs.revSize = r ("revSize"); refs.revDamp = r ("revDamp"); refs.revWidth = r ("revWidth"); refs.revMix = r ("revMix");
}

void StratusAudioProcessor::readParameters()
{
    auto& p = synthParams;

    p.voiceMode = refs.voiceMode.i();
    p.polyphony = refs.polyphony.i();
    p.glide = refs.glide.f();
    p.bendRange = refs.bendRange.i();

    for (size_t o = 0; o < 2; ++o)
    {
        auto& dst = p.osc[o];
        const auto& src = refs.osc[o];
        dst.on = src.on.b();
        dst.wave = src.wave.i();
        dst.morph = src.morph.f();
        dst.octave = src.oct.i();
        dst.semi = src.semi.i();
        dst.fine = src.fine.f();
        dst.level = src.level.f();
        dst.pan = src.pan.f();
        dst.unison = src.unison.i();
        dst.detune = src.detune.f();
        dst.spread = src.spread.f();
    }

    p.subLevel = refs.subLevel.f();
    p.subOctave = refs.subOct.i();
    p.noiseLevel = refs.noise.f();

    p.filterMode = refs.fltMode.i();
    p.cutoff = refs.cutoff.f();
    p.resonance = refs.reso.f();
    p.drive = refs.drive.f();
    p.envAmount = refs.fltEnv.f();
    p.keyTrack = refs.fltKey.f();

    p.ampEnv = { refs.ampA.f(), refs.ampD.f(), refs.ampS.f(), refs.ampR.f() };
    p.modEnv = { refs.modA.f(), refs.modD.f(), refs.modS.f(), refs.modR.f() };
    p.ampVelocity = refs.ampVel.f();

    for (size_t m = 0; m < (size_t) numModSlots; ++m)
        p.mods[m] = { refs.mod[m].src.i(), refs.mod[m].dst.i(), refs.mod[m].amt.f() };

    arpOn = refs.arpOn.b();
    arpSettings = { refs.arpMode.i(), refs.arpRate.i(), refs.arpOct.i(), refs.arpGate.f() };

    auto& f = fxParams;
    f.distOn = refs.distOn.b(); f.distDrive = refs.distDrive.f(); f.distMix = refs.distMix.f();
    f.chorusOn = refs.choOn.b(); f.chorusRate = refs.choRate.f(); f.chorusDepth = refs.choDepth.f(); f.chorusMix = refs.choMix.f();
    f.delayOn = refs.dlyOn.b(); f.delayDiv = refs.dlyDiv.i(); f.delayFeedback = refs.dlyFb.f(); f.delayMix = refs.dlyMix.f(); f.delayPing = refs.dlyPing.b();
    f.reverbOn = refs.revOn.b(); f.reverbSize = refs.revSize.f(); f.reverbDamp = refs.revDamp.f(); f.reverbWidth = refs.revWidth.f(); f.reverbMix = refs.revMix.f();
}

//==============================================================================
void StratusAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    bank.build (sampleRate);
    engine.prepare (sampleRate);
    for (auto& l : lfos)
        l.prepare (sampleRate);
    arp.prepare (sampleRate);
    fx.prepare (sampleRate, samplesPerBlock);

    for (auto& b : lfoBuffers)
        b.assign ((size_t) std::max (samplesPerBlock, 4096), 0.0f);

    masterGain.reset (sampleRate, 0.05);
    masterGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (refs.master.f(), -60.0f));
    lastArpOn = false;
}

bool StratusAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void StratusAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    buffer.clear();

    if (numSamples == 0 || buffer.getNumChannels() < 2)
        return;

    keyboardState.processNextMidiBuffer (midi, 0, numSamples, true);
    readParameters();

    // Host transport
    double bpm = 120.0, ppq = 0.0;
    bool playing = false;
    if (auto* hostPlayHead = getPlayHead())
    {
        if (auto pos = hostPlayHead->getPosition())
        {
            if (auto b = pos->getBpm()) bpm = *b;
            if (auto q = pos->getPpqPosition()) ppq = *q;
            playing = pos->getIsPlaying();
        }
    }

    // Arpeggiator rewrites the incoming MIDI
    if (arpOn != lastArpOn)
    {
        engine.releaseAll();
        arp.reset();
        lastArpOn = arpOn;
    }
    if (arpOn)
        arp.process (midi, numSamples, bpm, arpSettings);

    // Global LFOs
    for (size_t i = 0; i < 2; ++i)
    {
        if ((int) lfoBuffers[i].size() < numSamples)
            lfoBuffers[i].resize ((size_t) numSamples);  // only if the host exceeds the announced block size

        const auto& l = refs.lfo[i];
        lfos[i].process (lfoBuffers[i].data(), numSamples, l.shape.i(), l.rate.f(), l.sync.b(), l.div.i(), bpm, playing, ppq);
    }

    RenderContext ctx;
    ctx.params = &synthParams;
    ctx.bank = &bank;
    ctx.lfo[0] = lfoBuffers[0].data();
    ctx.lfo[1] = lfoBuffers[1].data();
    ctx.sampleRate = currentSampleRate;

    float* L = buffer.getWritePointer (0);
    float* R = buffer.getWritePointer (1);

    // Render voices, splitting the block at each MIDI event for sample accuracy.
    int pos = 0;
    for (const auto meta : midi)
    {
        const int eventPos = juce::jlimit (0, numSamples, meta.samplePosition);
        if (eventPos > pos)
        {
            engine.render (L, R, pos, eventPos - pos, ctx);
            pos = eventPos;
        }
        engine.handleMidi (meta.getMessage(), synthParams);
    }
    if (pos < numSamples)
        engine.render (L, R, pos, numSamples - pos, ctx);

    fx.process (buffer, fxParams, bpm);

    // Master volume + scope feed
    masterGain.setTargetValue (juce::Decibels::decibelsToGain (refs.master.f(), -60.0f));
    int w = scopeWritePos.load (std::memory_order_relaxed);
    for (int i = 0; i < numSamples; ++i)
    {
        const float g = masterGain.getNextValue();
        L[i] *= g;
        R[i] *= g;
        scope[(size_t) w].store ((L[i] + R[i]) * 0.5f, std::memory_order_relaxed);
        w = (w + 1) % scopeSize;
    }
    scopeWritePos.store (w, std::memory_order_relaxed);

    activeVoices.store (engine.getActiveVoiceCount(), std::memory_order_relaxed);
    midi.clear();
}

void StratusAudioProcessor::copyScope (float* dest, int numSamples) const noexcept
{
    numSamples = std::min (numSamples, scopeSize);
    const int end = scopeWritePos.load (std::memory_order_relaxed);
    for (int i = 0; i < numSamples; ++i)
        dest[i] = scope[(size_t) ((end - numSamples + i + scopeSize) % scopeSize)].load (std::memory_order_relaxed);
}

//==============================================================================
int StratusAudioProcessor::getNumPrograms()
{
    return (int) getFactoryPresets().size();
}

int StratusAudioProcessor::getCurrentProgram()
{
    return currentProgram;
}

void StratusAudioProcessor::setCurrentProgram (int index)
{
    // Hosts sometimes re-send the current program after restoring state; ignore
    // that so a saved project's sound isn't overwritten.
    if (index == currentProgram)
        return;
    loadFactoryPreset (index);
}

void StratusAudioProcessor::loadFactoryPreset (int index)
{
    if (! juce::isPositiveAndBelow (index, getNumPrograms()))
        return;
    currentProgram = index;
    presetManager.loadFactory (index);
    updateHostDisplay (ChangeDetails().withProgramChanged (true));
}

const juce::String StratusAudioProcessor::getProgramName (int index)
{
    const auto& presets = getFactoryPresets();
    return juce::isPositiveAndBelow (index, (int) presets.size()) ? presets[(size_t) index].name : juce::String();
}

void StratusAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("program", currentProgram, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void StratusAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
    {
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            currentProgram = tree.getProperty ("program", 0);
            apvts.replaceState (tree);
            presetManager.syncIndexFromName();

            // replaceState skips parameters whose stored value already matches the
            // (snapped) current value, which can leave e.g. a bool's raw normalised
            // value at 0.28 instead of 0. Push every parameter to its restored value.
            for (auto* p : getParameters())
            {
                if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
                {
                    if (auto* raw = apvts.getRawParameterValue (rp->paramID))
                    {
                        const float normalised = rp->convertTo0to1 (raw->load());
                        if (std::abs (normalised - rp->getValue()) > 1.0e-6f)
                            rp->setValueNotifyingHost (normalised);
                    }
                }
            }
        }
    }
}

juce::AudioProcessorEditor* StratusAudioProcessor::createEditor()
{
    return new StratusAudioProcessorEditor (*this);
}

// Plugin entry point
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new StratusAudioProcessor();
}
