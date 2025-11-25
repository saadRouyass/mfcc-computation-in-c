#ifndef WINDOW_H
#define WINDOW_H

#include "../config.h"

// Initialize the Hamming window coefficients
void init_hamming_window(float window[FRAME_SIZE]);

// Apply window to each frame
void apply_hamming_window(const float frames[NUM_FRAMES][FRAME_SIZE],
                          float windowed[NUM_FRAMES][FRAME_SIZE],
                          const float window[FRAME_SIZE]);

#endif
