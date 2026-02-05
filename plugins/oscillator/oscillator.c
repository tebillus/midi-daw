/* Oscillator Plugin - Polyphonic sine wave generator
 *
 * This plugin generates a polyphonic sine wave oscillator with controllable
 * frequency and amplitude per voice. Supports up to 16 simultaneous notes.
 */

#include "../../include/plugin_api.h"
#include <stdlib.h>
#include <math.h>

#define MAX_VOICES 16
#define MASTER_GAIN 0.5f

typedef struct {
    float phase[MAX_VOICES];
    float frequency[MAX_VOICES];
    float amplitude[MAX_VOICES];
    float target_amplitude[MAX_VOICES];
    int active_notes[121];
    int active_voices[MAX_VOICES];
    int num_active_voices;
    int release_samples[MAX_VOICES];
    float pitch_mod_amount;
} oscillator_data_t;

static int oscillator_init(plugin_instance_t *plugin)
{
    oscillator_data_t *data = malloc(sizeof(oscillator_data_t));
    if (!data) {
        return -1;
    }

    for (int i = 0; i < MAX_VOICES; i++) {
        data->phase[i] = 0.0f;
        data->frequency[i] = 0.0f;
        data->amplitude[i] = 0.5f;
        data->target_amplitude[i] = 0.5f;
        data->active_voices[i] = -1;
        data->release_samples[i] = 0;
    }

    for (int i = 0; i < 121; i++) {
        data->active_notes[i] = -1;
    }

    data->num_active_voices = 0;
    data->pitch_mod_amount = 0.0f;

    plugin->user_data = data;
    return 0;
}

static void oscillator_cleanup(plugin_instance_t *plugin)
{
    if (plugin->user_data) {
        free(plugin->user_data);
        plugin->user_data = NULL;
    }
}

static void oscillator_process(plugin_instance_t *plugin, float *output, int frames)
{
    oscillator_data_t *data = plugin->user_data;
    const float release_coefficient = 0.9995f;
    float pitch_multiplier = powf(2.0f, data->pitch_mod_amount / 12.0f);

    if (data->num_active_voices == 0) {
        for (int i = 0; i < frames * 2; i++) {
            output[i] = 0.0f;
        }
        return;
    }

    for (int i = 0; i < frames * 2; i++) {
        float sample = 0.0f;
        for (int voice = 0; voice < MAX_VOICES; voice++) {
            if (data->active_voices[voice] >= 0 || data->release_samples[voice] > 0) {
                if (data->release_samples[voice] > 0) {
                    data->amplitude[voice] *= release_coefficient;
                    data->release_samples[voice]--;
                }
                if (data->amplitude[voice] > 0.001f) {
                    sample += data->amplitude[voice] * sinf(data->phase[voice]);
                }
                data->phase[voice] += (data->frequency[voice] * pitch_multiplier / 48000.0f) * 6.28318530718f;
                if (data->phase[voice] > 6.28318530718f) {
                    data->phase[voice] -= 6.28318530718f;
                }
            }
        }
        output[i] = sample * MASTER_GAIN;
    }
}

static void oscillator_handle_note(plugin_instance_t *plugin, int channel, int note, int velocity)
{
    oscillator_data_t *data = plugin->user_data;

    if (velocity > 0) {
        int voice = -1;

        for (int i = 0; i < MAX_VOICES; i++) {
            if (data->active_voices[i] < 0) {
                voice = i;
                break;
            }
        }

        if (voice < 0) {
            voice = 0;
            for (int i = 1; i < MAX_VOICES; i++) {
                if (data->active_voices[i] < data->active_voices[voice]) {
                    voice = i;
                }
            }
            int old_note = data->active_voices[voice];
            if (old_note >= 0) {
                data->active_notes[old_note] = -1;
            }
        }

        data->active_voices[voice] = note;
        data->active_notes[note] = voice;
        data->frequency[voice] = 440.0f * powf(2.0f, (note - 81) / 12.0f);
        data->amplitude[voice] = (float)velocity / 127.0f;
        data->phase[voice] = 0.0f;

        data->num_active_voices++;
        if (data->num_active_voices > MAX_VOICES) {
            data->num_active_voices = MAX_VOICES;
        }
    } else {
        if (note >= 0 && note < 121 && data->active_notes[note] >= 0) {
            int voice = data->active_notes[note];
            data->active_notes[note] = -1;
            data->active_voices[voice] = -1;
            data->release_samples[voice] = 960;
            data->num_active_voices--;
        }
    }
}

static void oscillator_handle_pitch_mod(plugin_instance_t *plugin, float semitones)
{
    oscillator_data_t *data = plugin->user_data;
    data->pitch_mod_amount = semitones;
}

static plugin_instance_t oscillator_plugin = {
    .name = "oscillator",
    .user_data = NULL,
    .vtable = {
        .init = oscillator_init,
        .cleanup = oscillator_cleanup,
        .process = oscillator_process,
        .handle_note = oscillator_handle_note,
        .handle_pitch_mod = oscillator_handle_pitch_mod,
    }
};

PLUGIN_EXPORT(oscillator_plugin)