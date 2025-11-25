#ifndef FRAMING_H
#define FRAMING_H

#include "../config.h"

void frame_signal(const float *input, float frames[NUM_FRAMES][FRAME_SIZE]);

#endif
