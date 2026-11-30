// Offline smoke test: renders every factory preset with a held chord and
// checks the output is finite, audible, not clipping wildly, and that the
// voices decay to silence after release. Optionally writes WAV files.
//
// Usage: StratusRenderTest [outputDir]

#include <juce_audio_formats/juce_audio_formats.h>
#include "PluginProcessor.h"

namespace
{
struct Result { float peak = 0.0f, rms = 0.0f, tailPeak = 0.0f; bool finite = true; };

Result renderPreset (StratusAudioProcessor& proc, int program, double sr, const juce::File& outDir)
{
    proc.setCurrentProgram (program);
    proc.prepareToPlay (sr, 512);   // also resets state between presets

    const int block = 512;
    const int totalSamples = (int) (sr * 12.0);
    const int noteOffAt = (int) (sr * 2.0);
    juce::AudioBuffer<float> buffer (2, block);
    juce::AudioBuffer<float> recording (2, totalSamples);
    juce::MidiBuffer midi;

    const int chord[] = { 48, 60, 64, 67 };
    Result r;
    double sumSq = 0.0;
    int counted = 0;

    for (int pos = 0; pos < totalSamples; pos += block)
    {
        const int n = std::min (block, totalSamples - pos);
        buffer.setSize (2, n, false, false, true);
        midi.clear();

        if (pos == 0)
            for (int note : chord)
                midi.addEvent (juce::MidiMessage::noteOn (1, note, (juce::uint8) 100), 0);

        if (pos <= noteOffAt && noteOffAt < pos + n)
            for (int note : chord)
                midi.addEvent (juce::MidiMessage::noteOff (1, note), noteOffAt - pos);

        proc.processBlock (buffer, midi);

        for (int ch = 0; ch < 2; ++ch)
        {
            const float* d = buffer.getReadPointer (ch);
            recording.copyFrom (ch, pos, d, n);
            for (int i = 0; i < n; ++i)
            {
                if (! std::isfinite (d[i])) r.finite = false;
                const float a = std::abs (d[i]);
                if (pos + i < noteOffAt) { r.peak = std::max (r.peak, a); sumSq += (double) d[i] * d[i]; ++counted; }
                if (pos + i > totalSamples - (int) (sr * 0.25)) r.tailPeak = std::max (r.tailPeak, a);
            }
        }
    }

    r.rms = (float) std::sqrt (sumSq / std::max (1, counted));

    if (outDir != juce::File())
    {
        auto name = juce::File::createLegalFileName (juce::String (program).paddedLeft ('0', 2) + " " + proc.getProgramName (program)) + ".wav";
        auto file = outDir.getChildFile (name);
        file.deleteFile();
        juce::WavAudioFormat wav;
        if (auto stream = std::unique_ptr<juce::OutputStream> (file.createOutputStream()))
        {
            const auto options = juce::AudioFormatWriterOptions{}.withSampleRate (sr).withNumChannels (2).withBitsPerSample (16);
            if (auto writer = wav.createWriterFor (stream, options))
                writer->writeFromAudioSampleBuffer (recording, 0, totalSamples);
        }
    }
    return r;
}
} // namespace

int main (int argc, char* argv[])
{
    juce::ScopedJuceInitialiser_GUI init;

    juce::File outDir;
    if (argc > 1)
    {
        outDir = juce::File::getCurrentWorkingDirectory().getChildFile (argv[1]);
        outDir.createDirectory();
    }

    StratusAudioProcessor proc;
    proc.setPlayConfigDetails (0, 2, 48000.0, 512);

    int failures = 0;
    const int programs = proc.getNumPrograms();
    std::printf ("%-22s %8s %8s %10s\n", "Preset", "Peak", "RMS", "TailPeak");

    for (int i = 0; i < programs; ++i)
    {
        // Force a reload even for the current program.
        if (i == proc.getCurrentProgram())
            proc.loadFactoryPreset (i);

        const auto r = renderPreset (proc, i, 48000.0, outDir);
        const bool pass = r.finite && r.peak > 0.02f && r.peak < 1.5f && r.tailPeak < 0.01f;

        std::printf ("%-22s %8.3f %8.3f %10.4f %s\n", proc.getProgramName (i).toRawUTF8(), r.peak, r.rms, r.tailPeak, pass ? "ok" : "FAIL");
        if (! pass) ++failures;
    }

    // State round trip
    proc.loadFactoryPreset (5);
    juce::MemoryBlock state;
    proc.getStateInformation (state);
    proc.loadFactoryPreset (0);
    proc.setStateInformation (state.getData(), (int) state.getSize());
    const bool stateOk = proc.presetManager.getCurrentName() == proc.getProgramName (5)
                      && proc.presetManager.getCurrentFactoryIndex() == 5;
    std::printf ("State round trip: %s\n", stateOk ? "ok" : "FAIL");
    if (! stateOk) ++failures;

    // Editor construction smoke test
    {
        std::unique_ptr<juce::AudioProcessorEditor> editor (proc.createEditor());
        editor->setSize (1300, 900);
        std::printf ("Editor: ok (%d x %d)\n", editor->getWidth(), editor->getHeight());

        if (outDir != juce::File())
        {
            editor->setSize (1040, 720);
            std::function<juce::TextButton* (juce::Component&, const juce::String&)> findButton;
            findButton = [&findButton] (juce::Component& c, const juce::String& text) -> juce::TextButton*
            {
                if (auto* b = dynamic_cast<juce::TextButton*> (&c); b != nullptr && b->getButtonText() == text)
                    return b;
                for (auto* child : c.getChildren())
                    if (auto* found = findButton (*child, text))
                        return found;
                return nullptr;
            };

            proc.loadFactoryPreset (1);
            for (auto tab : { "SYNTH", "MODULATION", "ARP / FX" })
            {
                if (auto* b = findButton (*editor, tab))
                    b->onClick();
                const auto image = editor->createComponentSnapshot (editor->getLocalBounds(), true, 2.0f);
                juce::PNGImageFormat png;
                auto file = outDir.getChildFile (juce::File::createLegalFileName (juce::String ("ui_") + tab) + ".png");
                file.deleteFile();
                if (auto stream = file.createOutputStream())
                    png.writeImageToStream (image, *stream);
            }
        }
    }

    std::printf ("%s (%d failures)\n", failures == 0 ? "ALL PASSED" : "FAILED", failures);
    return failures == 0 ? 0 : 1;
}
