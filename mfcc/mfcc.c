#include "mfcc.h"
#include <math.h>
#include "../dsp/framing.h"
#include "../dsp/window.h"
#include "../dsp/fft.h"
#include "../dsp/mel_filter.h"
#include "../dsp/logscale.h"

// --- Utility: mean-variance normalization ---
static void normalize(float data[NUM_MELS])
{
    float mean = 0.0f;
    for (int i = 0; i < NUM_MELS; i++)
        mean += data[i];
    mean /= NUM_MELS;

    float std = 0.0f;
    for (int i = 0; i < NUM_MELS; i++)
        std += (data[i] - mean) * (data[i] - mean);
    std = sqrtf(std / NUM_MELS);

    for (int i = 0; i < NUM_MELS; i++)
        data[i] = (data[i] - mean) / (std + 1e-6f);
}

void mfcc_matrix(const float buffer[NUM_SAMPLES], float mfcc_out[NUM_FRAMES][NUM_MELS])
{
    // 1️⃣ Framing
    float frames[NUM_FRAMES][FRAME_SIZE];
    frame_signal(buffer, frames);

    // 2️⃣ Windowing
    float window[FRAME_SIZE];
    init_hamming_window(window);
    float windowed[NUM_FRAMES][FRAME_SIZE];
    apply_hamming_window(frames, windowed, window);

    // 3️⃣ FFT setup
    Complex X[FFT_SIZE];
    float power[FFT_SIZE / 2];

    // 4️⃣ Mel filterbank
    static float mel_filters[NUM_MELS][FFT_SIZE / 2];
    init_mel_filterbank(mel_filters, SAMPLE_RATE, FFT_SIZE, NUM_MELS);

    // 5️⃣ Process each frame
    for (int f = 0; f < NUM_FRAMES; f++)
    {
        // FFT input with zero-padding
        for (int n = 0; n < FRAME_SIZE; n++)
        {
            X[n].real = windowed[f][n];
            X[n].imag = 0.0f;
        }
        for (int n = FRAME_SIZE; n < FFT_SIZE; n++)
        {
            X[n].real = 0.0f;
            X[n].imag = 0.0f;
        }

        fft(X, FFT_SIZE);
        compute_power_spectrum(X, power, FFT_SIZE);

        // Mel filterbank
        float mel_energies[NUM_MELS];
        apply_mel_filterbank(power, mel_filters, mel_energies);

        // Logarithmic scale
        float mel_log[NUM_MELS];
        mel_log_scale(mel_energies, mel_log);

        // Mean-variance normalization
        normalize(mel_log);

        // Store in output matrix
        for (int m = 0; m < NUM_MELS; m++)
            mfcc_out[f][m] = mel_log[m];
    }
}
