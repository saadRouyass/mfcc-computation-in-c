#include "framing.h"
#include <string.h>  // for memset

void frame_signal(const float *input, float frames[NUM_FRAMES][FRAME_SIZE])
{
    for (int i = 0; i < NUM_FRAMES; i++)
    {
        int start = i * FRAME_STEP;

        // Zero-fill frame (important for last frame padding)
        memset(frames[i], 0, sizeof(float) * FRAME_SIZE);

        // Copy samples (if within signal length)
        int available = NUM_SAMPLES - start;
        int copy_len = (available > FRAME_SIZE) ? FRAME_SIZE : available;

        for (int j = 0; j < copy_len; j++)
        {
            frames[i][j] = input[start + j];
        }
    }
}
