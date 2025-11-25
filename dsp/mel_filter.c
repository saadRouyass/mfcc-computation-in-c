#include "mel_filter.h"
#include <math.h>
#include <stdlib.h>

static float hz_to_mel(float hz)
{
    return 2595.0f * log10f(1.0f + hz / 700.0f);
}

static float mel_to_hz(float mel)
{
    return 700.0f * (powf(10.0f, mel / 2595.0f) - 1.0f);
}

void init_mel_filterbank(float mel_filters[NUM_MELS][FFT_SIZE/2],
                         int sample_rate, int fft_size, int num_mels)
{
    int num_fft_bins = fft_size / 2; // FFT_SIZE/2 = 256 now
    float f_min = 0.0f;
    float f_max = sample_rate / 2.0f;

    float mel_min = hz_to_mel(f_min);
    float mel_max = hz_to_mel(f_max);

    // Compute mel points
    float mel_points[num_mels + 2];
    for (int i = 0; i < num_mels + 2; i++)
        mel_points[i] = mel_min + (mel_max - mel_min) * i / (num_mels + 1);

    // Convert mel points to Hz
    float hz_points[num_mels + 2];
    for (int i = 0; i < num_mels + 2; i++)
        hz_points[i] = mel_to_hz(mel_points[i]);

    // Convert Hz points to FFT bin numbers
    int bin_points[num_mels + 2];
    for (int i = 0; i < num_mels + 2; i++)
        bin_points[i] = (int)floorf((fft_size + 1) * hz_points[i] / sample_rate);

    // Clear filterbank
    for (int m = 0; m < num_mels; m++)
        for (int k = 0; k < num_fft_bins; k++)
            mel_filters[m][k] = 0.0f;

    // Create triangular filters
    for (int m = 0; m < num_mels; m++)
    {
        int f_m_minus = bin_points[m];
        int f_m = bin_points[m + 1];
        int f_m_plus = bin_points[m + 2];

        for (int k = f_m_minus; k < f_m; k++)
            mel_filters[m][k] = (float)(k - f_m_minus) / (f_m - f_m_minus);

        for (int k = f_m; k < f_m_plus; k++)
            mel_filters[m][k] = (float)(f_m_plus - k) / (f_m_plus - f_m);
    }
}

void apply_mel_filterbank(const float power[FFT_SIZE/2],
                          const float mel_filters[NUM_MELS][FFT_SIZE/2],
                          float mel_energies[NUM_MELS])
{
    for (int m = 0; m < NUM_MELS; m++)
    {
        mel_energies[m] = 0.0f;
        for (int k = 0; k < FFT_SIZE/2; k++)
            mel_energies[m] += power[k] * mel_filters[m][k];
    }
}
