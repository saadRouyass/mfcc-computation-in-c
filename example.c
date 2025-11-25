#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include "mfcc/mfcc.h"
#include <stdint.h>


int16_t int_buffer[NUM_SAMPLES];
float float_buffer[NUM_SAMPLES];

void int16_to_float(const int16_t *in, float *out, int num_samples) {
    for (int i = 0; i < num_samples; i++) {
        out[i] = (float)in[i] ;  
    }
}


int main(void)
{
    // Example usage of mfcc_matrix
    float audio_buffer[NUM_SAMPLES]; // Input audio buffer

    float mfcc_features[NUM_FRAMES][NUM_MELS]; // Output MFCC features
    int16_to_float(int_buffer, float_buffer, 16000);
    mfcc_matrix(int_buffer, mfcc_features);
    
    return 0;
}
