# Stratus

Stratus is a wavetable synthesizer plugin (VST3) for FL Studio and other DAWs on Windows. It also builds as a standalone app.

## Features

| Section | What's in it |
|---|---|
| **Oscillators A & B** | 10 band-limited wavetables (Sine, Triangle, Saw, Square, Pulse, Organ, Glass, Vocal, Digital, Hollow). **Morph** blends into the next table. Octave, semitone and fine tuning. Up to 7-voice unison with detune and stereo spread. |
| **Sub / Noise** | Sine sub oscillator (-1 or -2 octaves) and white noise. |
| **Voice** | Poly (up to 16 voices), Mono, Legato. Glide and pitch bend range. |
| **Filter** | Low Pass 12/24, High Pass, Band Pass, Notch. Drive, envelope amount, key tracking. |
| **Envelopes** | Amp ADSR with velocity sensitivity, plus a separate Mod ADSR. |
| **LFOs** | 2 LFOs with 7 shapes (including Sample & Hold and Smooth Random). Free running in Hz or synced to the FL Studio tempo. |
| **Mod Matrix** | 8 slots. **Sources:** LFO 1/2, Mod Env, Amp Env, Velocity, Mod Wheel, Aftertouch, Key, Random. **Destinations:** pitch, per-oscillator pitch, vibrato, morph, levels, noise, detune, cutoff, resonance, amp, pan. |
| **Arpeggiator** | Up, Down, Up/Down, Random, As Played. 1/4 to 1/32 (with triplets), 1–4 octaves, gate length. Tempo synced. |
| **Effects** | Distortion, Chorus, tempo-synced Delay (with ping-pong), Reverb. |
| **Presets** | 32 factory presets plus Init: Pads, Atmospheres, Leads, Bass, Keys, Plucks, Bells, Strings & Brass, Arps, FX. Save your own with **SAVE**. They go to `Documents\Stratus\Presets`. FL Studio's own preset menu also lists the factory presets. |
| **UI** | Resizable window with 3 pages (Synth / Modulation / Arp+FX). Live waveform, filter-curve, envelope and LFO displays, an output scope and an on-screen keyboard. |

## Install in FL Studio (Windows)

1. Open this repo on GitHub and go to **Actions**, then **Build Windows VST3**.
2. Open the latest green run and download the **Stratus-Windows-x64** artifact. If someone pushed a `v*` tag, the zip is also on the **Releases** page.
3. Unzip it and copy the **`Stratus.vst3`** folder into `C:\Program Files\Common Files\VST3\`.
4. In FL Studio, open **Options → Manage plugins**, then click **Find installed plugins**.
5. Add Stratus to the Channel Rack: click **+** and look under **Synth**/**Generators**, or search "Stratus".

`Stratus.exe` is the standalone version. It's handy for trying sounds without a DAW.

### Tips
- Double-click any knob to reset it.
- Drag the bottom-right corner to resize the window.
- **Mod Wheel** and **Aftertouch** only work once you route them in the Mod Matrix (for example *Mod Wheel → Filter Cutoff*).
- Morph sweeps from the selected wave into the next one in the list. Try putting LFO → Osc A Morph in the matrix.

## Building it yourself

You need CMake 3.22+ and Visual Studio 2022 (or newer) with the "Desktop development with C++" workload. JUCE downloads automatically.

```bat
cmake -S . -B build -A x64
cmake --build build --config Release --target Stratus_VST3 Stratus_Standalone
```

The plugin ends up in `build\Stratus_artefacts\Release\VST3\Stratus.vst3`.

To use a local JUCE checkout instead of downloading one, add `-DSTRATUS_JUCE_DIR=path\to\JUCE`.

### Offline render test

```bat
cmake -S . -B build -A x64 -DSTRATUS_BUILD_TESTS=ON
cmake --build build --config Release --target StratusRenderTest
build\StratusRenderTest_artefacts\Release\StratusRenderTest.exe out
```

This renders every factory preset and checks the output. Pass a folder name (like `out`) to also write WAV files and UI screenshots there.

## Project layout

```
Source/
  Parameters.*      all automatable parameters (IDs, ranges, defaults)
  Wavetable.*       band-limited wavetable generation (FFT, one mip level per octave)
  Voice.*           oscillators, unison, sub/noise, filter, envelopes, mod matrix
  SynthEngine.*     voice allocation, mono/legato note stack, sustain, MIDI CCs
  Modulators.h      LFOs
  Arpeggiator.*     sample-accurate, tempo-synced arpeggiator
  Effects.*         distortion, chorus, delay, reverb
  Presets.*         factory presets + user preset save/load
  PluginProcessor.* the plugin itself
  PluginEditor.*, LookAndFeel.*, Displays.*   the UI
Tests/RenderTest.cpp
```

## License note

Stratus is built on [JUCE](https://juce.com). JUCE is free for personal use under the AGPLv3. If you distribute or sell the plugin, check JUCE's license terms, which may require a JUCE license or releasing your source.
