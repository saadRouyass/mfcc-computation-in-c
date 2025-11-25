#ifndef CONFIG_H
#define CONFIG_H

// --- Audio parameters ---
#define SAMPLE_RATE     16000       // Hz
#define DURATION        1.0f        // seconds
#define NUM_SAMPLES     ((int)(SAMPLE_RATE * DURATION))  // 16000 samples

// --- Framing parameters ---
#define FRAME_SIZE      256          // samples per frame (25 ms)
#define FRAME_STEP      128          // samples step between frames (10 ms)
#define NUM_FRAMES      ((NUM_SAMPLES - FRAME_SIZE) / FRAME_STEP + 1)  // 99 frames

// --- FFT parameters ---
#define FFT_SIZE        256          // use next power of two >= FRAME_SIZE
                                       // for zero-padding if needed

// --- Mel spectrogram ---
#define NUM_MELS        32           // number of Mel filters

#endif
