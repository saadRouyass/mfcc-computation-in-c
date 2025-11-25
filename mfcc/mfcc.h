#ifndef MFCC_H
#define MFCC_H

#include "../config.h"

// Compute MFCC matrix for 1-second audio buffer
// buffer: input audio buffer [NUM_SAMPLES]
// mfcc_out: output matrix [NUM_FRAMES][NUM_MELS]
void mfcc_matrix(const float buffer[NUM_SAMPLES], float mfcc_out[NUM_FRAMES][NUM_MELS]);

#endif
