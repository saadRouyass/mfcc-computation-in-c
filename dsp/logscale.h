#ifndef LOGSCALE_H
#define LOGSCALE_H

#include "../config.h"

// Convert Mel energies to log scale
void mel_log_scale(const float mel_in[NUM_MELS], float mel_out[NUM_MELS]);

#endif
