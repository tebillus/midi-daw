/* Audio Backend - ALSA PCM output wrapper
 *
 * This module provides a clean interface for ALSA PCM playback.
 * It handles device initialization, buffer management, and audio output.
 * Using float buffers internally and converting to int16 for ALSA.
 *
 * Configuration:
 * Sample rate: 48000 Hz
 * Channels: 2 (stereo)
 * Buffer size: 512 frames
 * Format: S16_LE (16-bit little-endian)
 */

#ifndef AUDIO_BACKEND_H
#define AUDIO_BACKEND_H

#include <alsa/asoundlib.h>

/* Audio context structure
 *
 * Holds all state for ALSA PCM audio output.
 * Buffers are double-buffered for glitch-free playback.
 */
typedef struct {
    snd_pcm_t *handle;         /* ALSA PCM handle */
    int32_t *buffer;          /* Double-buffered output buffer */
    size_t buffer_size;        /* Size in frames */
    int rate;                  /* Sample rate */
    int channels;              /* Number of channels */
} audio_context_t;

/* Function: audio_init
 * Purpose: Initialize ALSA PCM audio output device
 * Parameters: ctx (pointer to audio context), device (ALSA device name, e.g. "default")
 * Returns: 0 on success, negative code on failure
 *
 * Initializes hardware parameters and allocates audio buffers.
 */
int audio_init(audio_context_t *ctx, const char *device);

/* Function: audio_write
 * Purpose: Write audio frames to PCM device
 * Parameters: ctx (audio context), data (sample data), frames (frame count)
 * Returns: number of frames written, negative on failure
 */
int audio_write(audio_context_t *ctx, const int32_t *data, int frames);

/* Function: audio_cleanup
 * Purpose: Release ALSA resources and buffers
 * Parameters: ctx (audio context)
 * Returns: 0 on success
 */
int audio_cleanup(audio_context_t *ctx);

#endif /* AUDIO_BACKEND_H */