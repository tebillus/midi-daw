/* Audio Backend Implementation for ALSA PCM
 *
 * This module handles low-level ALSA PCM operations for audio output.
 */

#include "audio_backend.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_RATE 48000
#define DEFAULT_CHANNELS 2
#define DEFAULT_FRAMES 128

/* Function: audio_init
 * Purpose: Initialize ALSA PCM audio output device
 * Parameters: ctx (audio context pointer), device (ALSA device name)
 * Returns: 0 on success, -1 on ALSA open failure
 */
int audio_init(audio_context_t *ctx, const char *device)
{
    int err;

    static const char *devices[] = {
        "default",
        "sysdefault",
        "plughw:0",
        "pulse",
        NULL
    };

    const char **dev = (device && strcmp(device, "default") != 0) ? &device : devices;

    for (int i = 0; dev[i] != NULL; i++) {
        err = snd_pcm_open(&ctx->handle, dev[i], SND_PCM_STREAM_PLAYBACK, 0);
        if (err >= 0) {
            printf("Opened audio device: %s\n", dev[i]);
            break;
        }
    }

    if (!ctx->handle) {
        fprintf(stderr, "Failed to open any audio device\n");
        return -1;
    }

    /* Set audio parameters */
    snd_pcm_hw_params_t *hw_params;
    snd_pcm_hw_params_alloca(&hw_params);
    snd_pcm_hw_params_any(ctx->handle, hw_params);

    /* Access type: interleaved */
    snd_pcm_hw_params_set_access(ctx->handle, hw_params, SND_PCM_ACCESS_RW_INTERLEAVED);

    /* Sample format: 16-bit little-endian */
    snd_pcm_hw_params_set_format(ctx->handle, hw_params, SND_PCM_FORMAT_S16_LE);

    /* Number of channels: 2 (stereo) */
    snd_pcm_hw_params_set_channels(ctx->handle, hw_params, DEFAULT_CHANNELS);

    /* Set sample rate near target */
    unsigned int rate = DEFAULT_RATE;
    snd_pcm_hw_params_set_rate_near(ctx->handle, hw_params, &rate, 0);

    /* Set buffer size */
    snd_pcm_hw_params_set_buffer_size(ctx->handle, hw_params, DEFAULT_FRAMES);

    /* Apply hardware parameters */
    err = snd_pcm_hw_params(ctx->handle, hw_params);
    if (err < 0) {
        snd_pcm_close(ctx->handle);
        return -1;
    }

    /* Allocate output buffer (interleaved stereo) */
    ctx->buffer_size = DEFAULT_FRAMES * DEFAULT_CHANNELS;
    ctx->buffer = malloc(ctx->buffer_size * sizeof(int32_t));
    if (!ctx->buffer) {
        snd_pcm_close(ctx->handle);
        return -1;
    }

    /* Store configuration */
    ctx->rate = rate;
    ctx->channels = DEFAULT_CHANNELS;

    /* Prepare PCM for use */
    snd_pcm_prepare(ctx->handle);

    return 0;
}

/* Function: audio_write
 * Purpose: Write audio frames to PCM device
 * Parameters: ctx (audio context), data (sample data), frames (frame count)
 * Returns: number of frames written, negative on failure
 */
int audio_write(audio_context_t *ctx, const int32_t *data, int frames)
{
    /* Convert int32 to int16 (scale down) */
    int16_t *output = (int16_t *)ctx->buffer;
    int total_samples = frames * ctx->channels;

    for (int i = 0; i < total_samples; i++) {
        /* Clamp and scale from int32 to int16 */
        int32_t sample = data[i];
        if (sample > 2147483647) sample = 2147483647;
        if (sample < -2147483648) sample = -2147483648;
        output[i] = (int16_t)(sample >> 16);
    }

    /* Write to ALSA PCM */
    snd_pcm_sframes_t written = snd_pcm_writei(ctx->handle, ctx->buffer, total_samples / ctx->channels);

    return (written < 0) ? (int)written : (int)written;
}

/* Function: audio_cleanup
 * Purpose: Release ALSA resources and buffers
 * Parameters: ctx (audio context)
 * Returns: 0 on success
 */
int audio_cleanup(audio_context_t *ctx)
{
    if (ctx->handle) {
        snd_pcm_drain(ctx->handle);
        snd_pcm_close(ctx->handle);
        ctx->handle = NULL;
    }

    if (ctx->buffer) {
        free(ctx->buffer);
        ctx->buffer = NULL;
    }

    return 0;
}
