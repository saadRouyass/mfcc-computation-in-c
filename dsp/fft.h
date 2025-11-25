#ifndef FFT_H
#define FFT_H

#include "../config.h"

// Simple struct for complex numbers
typedef struct {
    float real;
    float imag;
} Complex;

// Compute FFT (in-place)
void fft(Complex *x, int N);

// Compute power spectrum from FFT output
void compute_power_spectrum(const Complex *fft_out, float *power, int N);

#endif
