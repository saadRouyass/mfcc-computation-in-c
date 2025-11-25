#include "../config.h"
#include <math.h>
void normalize(float data[NUM_MELS])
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
        data[i] = (data[i] - mean) / (std + 1e-6f);  // avoid divide by zero
}
