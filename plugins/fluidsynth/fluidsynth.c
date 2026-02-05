#include "../../include/plugin_api.h"
#include <fluidsynth.h>
#include <stdlib.h>
#include <string.h>

/* Fluidsound plugin private state */
typedef struct {
    fluid_synth_t *synth;
    fluid_settings_t *settings;
    int sfont_id;
} fluidsound_data_t;

/* Function: fluidsound_init
 * Purpose: Initialize Fluidsynth and load default SoundFont
 * Parameters: plugin (plugin instance)
 * Returns: 0 on success, negative on failure
 */
static int fluidsound_init(plugin_instance_t *plugin)
{
    fluidsound_data_t *data = malloc(sizeof(fluidsound_data_t));
    if (!data) {
        return -1;
    }

    /* Create fluidsynth settings */
    data->settings = new_fluid_settings();
    if (!data->settings) {
        free(data);
        return -1;
    }

    /* Create synthesizer */
    data->synth = new_fluid_synth(data->settings);
    if (!data->synth) {
        delete_fluid_settings(data->settings);
        free(data);
        return -1;
    }

    /* Load default SoundFont (FluidR3_GM) */
    const char *sfont_path = "/usr/share/soundfonts/FluidR3_GM.sf2";
    data->sfont_id = fluid_synth_sfload(data->synth, sfont_path, 1);
    if (data->sfont_id < 0) {
        /* Try alternative path if default not found */
        sfont_path = "/usr/share/soundfonts/FluidR3_GM.sf2";
        data->sfont_id = fluid_synth_sfload(data->synth, sfont_path, 1);
        if (data->sfont_id < 0) {
            delete_fluid_synth(data->synth);
            delete_fluid_settings(data->settings);
            free(data);
            return -1;
        }
    }

    /* Select preset 0 (default sound) */
    fluid_synth_program_select(data->synth, 0, data->sfont_id, 0, 0);
    fluid_synth_program_select(data->synth, 9, data->sfont_id, 0, 0);

    plugin->user_data = data;
    return 0;
}

/* Function: fluidsound_cleanup
 * Purpose: Release Fluidsynth resources
 * Parameters: plugin (plugin instance)
 */
static void fluidsound_cleanup(plugin_instance_t *plugin)
{
    if (!plugin->user_data) {
        return;
    }

    fluidsound_data_t *data = plugin->user_data;

    if (data->synth) {
        delete_fluid_synth(data->synth);
    }
    if (data->settings) {
        delete_fluid_settings(data->settings);
    }

    free(data);
    plugin->user_data = NULL;
}

/* Function: fluidsound_process
 * Purpose: Process audio through fluidsynth
 * Parameters: plugin (instance), output (buffer), frames (sample count)
 */
static void fluidsound_process(plugin_instance_t *plugin, float *output, int frames)
{
    fluidsound_data_t *data = plugin->user_data;
    fluid_synth_write_float(data->synth, frames, output, 0, 1, output, 1, 1);
}

/* Function: fluidsound_handle_note
 * Purpose: Handle note on/off events to fluidsynth
 * Parameters: plugin (instance), channel (MIDI channel), note (note number), velocity (velocity)
 */
static void fluidsound_handle_note(plugin_instance_t *plugin, int channel, int note, int velocity)
{
    fluidsound_data_t *data = plugin->user_data;

    if (velocity > 0) {
        fluid_synth_noteon(data->synth, channel, note, velocity);
    } else {
        fluid_synth_noteoff(data->synth, channel, note);
    }
}

/* Function: fluidsound_handle_cc
 * Purpose: Handle control changes to fluidsynth
 * Parameters: plugin (instance), channel (MIDI channel), cc (controller number), value (controller value)
 */
static void fluidsound_handle_cc(plugin_instance_t *plugin, int channel, int cc, int value)
{
    fluidsound_data_t *data = plugin->user_data;
    fluid_synth_cc(data->synth, channel, cc, value);
}

/* Function: fluidsound_handle_pitch_mod
 * Purpose: Handle pitch modulation (no-op for fluidsynth)
 * Parameters: plugin (instance), semitones (pitch shift amount)
 *
 * Fluidsynth handles pitch via bank/program selection, not CC1 modulation.
 * This callback exists for API compatibility but has no effect.
 */
static void fluidsound_handle_pitch_mod(plugin_instance_t *plugin, float semitones)
{
    (void)plugin;
    (void)semitones;
}

/* Static plugin instance */
static plugin_instance_t fluidsound_plugin = {
    .name = "fluidsound",
    .user_data = NULL,
    .vtable = {
        .init = fluidsound_init,
        .cleanup = fluidsound_cleanup,
        .process = fluidsound_process,
        .handle_note = fluidsound_handle_note,
        .handle_cc = fluidsound_handle_cc,
        .handle_pitch_mod = fluidsound_handle_pitch_mod,
    }
};

PLUGIN_EXPORT(fluidsound_plugin)
