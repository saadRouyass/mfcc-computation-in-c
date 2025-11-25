#ifndef MEL_FILTER_H
#define MEL_FILTER_H

#include "../config.h"

// Initialize the Mel filterbank coefficients
void init_mel_filterbank(float mel_filters[NUM_MELS][FFT_SIZE/2],
                         int sample_rate, int fft_size, int num_mels);

// Apply filterbank to power spectrum of one frame
void apply_mel_filterbank(const float power[FFT_SIZE/2],
                          const float mel_filters[NUM_MELS][FFT_SIZE/2],
                          float mel_energies[NUM_MELS]);

#endif
