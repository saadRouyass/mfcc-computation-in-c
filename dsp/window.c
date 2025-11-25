#include "window.h"
#include <math.h>

#define M_PI 3.14159265358979323846

void init_hamming_window(float window[FRAME_SIZE])
{
    for (int n = 0; n < FRAME_SIZE; n++)
    {
        window[n] = 0.54f - 0.46f * cosf((2.0f * M_PI * n) / (FRAME_SIZE - 1));
    }
}

void apply_hamming_window(const float frames[NUM_FRAMES][FRAME_SIZE],
                          float windowed[NUM_FRAMES][FRAME_SIZE],
                          const float window[FRAME_SIZE])
{
    for (int i = 0; i < NUM_FRAMES; i++)
    {
        for (int n = 0; n < FRAME_SIZE; n++)
        {
            windowed[i][n] = frames[i][n] * window[n];
        }
    }
}
