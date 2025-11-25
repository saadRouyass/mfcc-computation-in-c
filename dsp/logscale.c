#include "logscale.h"
#include <math.h>

void mel_log_scale(const float mel_in[NUM_MELS], float mel_out[NUM_MELS])
{
    const float epsilon = 1e-6f;
    for (int i = 0; i < NUM_MELS; i++)
    {
        mel_out[i] = logf(mel_in[i] + epsilon);
    }
}
