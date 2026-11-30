#include "Wavetable.h"
#include <complex>
#include <cmath>

namespace stratus
{
namespace
{
struct Partial { float sinAmp = 0.0f, cosAmp = 0.0f; };

float hash01 (int n)
{
    auto x = (juce::uint32) n * 2654435761u;
    x ^= x >> 13;
    x *= 0x5bd1e995u;
    x ^= x >> 15;
    return (float) (x & 0xffffffu) / (float) 0xffffffu;
}

float sq (float x) { return x * x; }

Partial partialFor (int wave, int n)
{
    Partial p;
    const float fn = (float) n;
    const float pi = juce::MathConstants<float>::pi;

    switch (wave)
    {
        case Wave::Sine:
            if (n == 1) p.sinAmp = 1.0f;
            break;

        case Wave::Triangle:
            if (n % 2 == 1) p.sinAmp = (((n - 1) / 2) % 2 == 0 ? 1.0f : -1.0f) / (fn * fn);
            break;

        case Wave::Saw:
            p.sinAmp = (n % 2 == 1 ? 1.0f : -1.0f) / fn;
            break;

        case Wave::Square:
            if (n % 2 == 1) p.sinAmp = 1.0f / fn;
            break;

        case Wave::Pulse:   // 25% duty cycle
            p.cosAmp = std::sin (pi * fn * 0.25f) / fn;
            break;

        case Wave::Organ:   // drawbar-style harmonic set
        {
            static const float drawbars[] = { 0.0f, 1.0f, 0.75f, 0.5f, 0.55f, 0.0f, 0.35f, 0.0f, 0.3f,
                                              0.0f, 0.15f, 0.0f, 0.12f, 0.0f, 0.0f, 0.0f, 0.08f };
            if (n < 17) p.sinAmp = drawbars[n];
            break;
        }

        case Wave::Glass:   // sparse, bright partials
            switch (n)
            {
                case 1:  p.sinAmp = 1.0f;  break;
                case 3:  p.sinAmp = 0.2f;  break;
                case 5:  p.sinAmp = 0.55f; break;
                case 7:  p.sinAmp = 0.12f; break;
                case 9:  p.sinAmp = 0.4f;  break;
                case 13: p.sinAmp = 0.28f; break;
                case 17: p.sinAmp = 0.2f;  break;
                case 22: p.sinAmp = 0.12f; break;
                case 28: p.sinAmp = 0.08f; break;
                default: break;
            }
            break;

        case Wave::Vocal:   // saw shaped by formant-like humps
        {
            const float f = 0.12f + 1.4f * std::exp (-sq (fn - 4.0f) / 3.0f)
                                  + 0.9f * std::exp (-sq (fn - 10.0f) / 6.0f)
                                  + 0.4f * std::exp (-sq (fn - 17.0f) / 10.0f);
            p.sinAmp = f / fn;
            break;
        }

        case Wave::Digital: // deterministic "random" spectrum
        {
            float amp = (0.25f + 0.75f * hash01 (n)) / std::pow (fn, 0.85f);
            if (n % 3 == 0) amp *= 1.6f;
            p.sinAmp = hash01 (n + 977) > 0.5f ? amp : -amp;
            break;
        }

        case Wave::Hollow:  // narrow 12.5% pulse, nasal tone
            p.cosAmp = std::sin (pi * fn * 0.125f) / fn;
            break;

        default:
            break;
    }
    return p;
}
} // namespace

void WavetableBank::build (double sampleRate)
{
    if (isBuiltFor (sampleRate))
        return;

    data.assign ((size_t) numWaves * numLevels * (tableSize + 1), 0.0f);

    juce::dsp::FFT fft (11); // 2^11 == tableSize
    static_assert (tableSize == 2048, "FFT order must match the table size");

    std::vector<std::complex<float>> spectrum ((size_t) tableSize), output ((size_t) tableSize);

    for (int w = 0; w < numWaves; ++w)
    {
        float scale = 1.0f;

        for (int level = 0; level < numLevels; ++level)
        {
            const double topFreq = 27.5 * std::pow (2.0, (double) level);
            const int maxHarmonic = juce::jlimit (1, tableSize / 2 - 1,
                                                  (int) std::floor (sampleRate * 0.5 * 0.92 / topFreq));

            std::fill (spectrum.begin(), spectrum.end(), std::complex<float> {});

            for (int n = 1; n <= maxHarmonic; ++n)
            {
                const auto partial = partialFor (w, n);
                if (partial.sinAmp == 0.0f && partial.cosAmp == 0.0f)
                    continue;

                spectrum[(size_t) n] = { partial.cosAmp * 0.5f, -partial.sinAmp * 0.5f };
                spectrum[(size_t) (tableSize - n)] = std::conj (spectrum[(size_t) n]);
            }

            fft.perform (spectrum.data(), output.data(), true);

            auto* t = const_cast<float*> (table (w, level));
            for (int i = 0; i < tableSize; ++i)
                t[i] = output[(size_t) i].real();

            // Normalise every level of a wave with the gain of its full-bandwidth
            // version so loudness stays consistent across the keyboard.
            if (level == 0)
            {
                float peak = 0.0f;
                for (int i = 0; i < tableSize; ++i)
                    peak = std::max (peak, std::abs (t[i]));
                scale = peak > 0.0f ? 1.0f / peak : 1.0f;
            }

            for (int i = 0; i < tableSize; ++i)
                t[i] *= scale;

            t[tableSize] = t[0]; // guard point for interpolation
        }
    }

    built = true;
    builtRate = sampleRate;
}

int WavetableBank::levelForFrequency (float hz) const noexcept
{
    if (hz <= 27.5f)
        return 0;
    return juce::jlimit (0, numLevels - 1, (int) std::ceil (std::log2 (hz / 27.5f)));
}
} // namespace stratus
