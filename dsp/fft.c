#include "fft.h"
#include <math.h>

#define M_PI 3.14159265358979323846
// --- Helper: bit reversal ---
static unsigned int reverse_bits(unsigned int x, int n)
{
    unsigned int result = 0;
    for (int i = 0; i < n; i++)
    {
        if (x & (1u << i))
            result |= 1u << (n - 1 - i);
    }
    return result;
}

// --- In-place Radix-2 FFT ---
void fft(Complex *x, int N)
{
    int logN = 0;
    int k = N;
    while (k >>= 1)
        logN++;

    // Bit reversal reordering
    for (int i = 0; i < N; i++)
    {
        unsigned int j = reverse_bits(i, logN);
        if (j > i)
        {
            Complex temp = x[i];
            x[i] = x[j];
            x[j] = temp;
        }
    }

    // FFT
    for (int s = 1; s <= logN; s++)
    {
        int m = 1 << s;
        float wm_real = cosf(-2.0f * M_PI / m);
        float wm_imag = sinf(-2.0f * M_PI / m);

        for (int k = 0; k < N; k += m)
        {
            float w_real = 1.0f;
            float w_imag = 0.0f;

            for (int j = 0; j < m / 2; j++)
            {
                Complex t;
                t.real = w_real * x[k + j + m / 2].real - w_imag * x[k + j + m / 2].imag;
                t.imag = w_real * x[k + j + m / 2].imag + w_imag * x[k + j + m / 2].real;

                Complex u = x[k + j];

                // Butterfly
                x[k + j].real = u.real + t.real;
                x[k + j].imag = u.imag + t.imag;
                x[k + j + m / 2].real = u.real - t.real;
                x[k + j + m / 2].imag = u.imag - t.imag;

                // Update twiddle factor
                float w_tmp = w_real;
                w_real = w_real * wm_real - w_imag * wm_imag;
                w_imag = w_tmp * wm_imag + w_imag * wm_real;
            }
        }
    }
}

// --- Compute Power Spectrum ---
void compute_power_spectrum(const Complex *fft_out, float *power, int N)
{
    int half_N = N / 2;
    for (int i = 0; i < half_N; i++)
    {
        power[i] = fft_out[i].real * fft_out[i].real + fft_out[i].imag * fft_out[i].imag;
    }
}
