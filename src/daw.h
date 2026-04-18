/* DAW - Consolidated header for the MIDI DAW framework
 *
 * All type definitions and function prototypes for the DAW subsystems:
 * audio backend, MIDI input, plugin management, mapping presets,
 * and DSP processing (audio graph).
 */

#ifndef DAW_H
#define DAW_H

#include <alsa/asoundlib.h>
#include <stdint.h>
#include "../include/plugin_api.h"

/* --- Audio Backend (ALSA PCM) --- */

typedef struct {
    snd_pcm_t *handle;
    int32_t *buffer;
    size_t buffer_size;
    int rate;
    int channels;
} audio_context_t;

/* --- MIDI Input --- */

#define MAX_MIDI_HANDLERS 256

typedef void (*midi_handler_fn)(const snd_seq_event_t *ev, void *user_data);

typedef struct {
    snd_seq_t *handle;
    int input_port;
    snd_seq_addr_t source_addr;
    midi_handler_fn handlers[MAX_MIDI_HANDLERS];
    void *handler_data[MAX_MIDI_HANDLERS];
    int cc_mapping[128];
} midi_context_t;

/* Function: midi_init
 * Purpose: Initialize ALSA sequencer MIDI input
 * Parameters: ctx (pointer to MIDI context)
 * Returns: 0 on success, negative on failure
 */
int midi_init(midi_context_t *ctx);

/* Function: midi_process
 * Purpose: Process incoming MIDI events from sequencer
 * Parameters: ctx (MIDI context)
 * Returns: 0 on success
 */
int midi_process(midi_context_t *ctx);

/* Function: midi_cleanup
 * Purpose: Release ALSA sequencer resources
 * Parameters: ctx (MIDI context)
 * Returns: 0 on success
 */
int midi_cleanup(midi_context_t *ctx);

/* Function: midi_register_handler
 * Purpose: Register a handler for specific MIDI event type
 * Parameters: ctx (MIDI context), type (event type), fn (handler function), data (user data)
 * Returns: 0 on success, negative on invalid event type
 */
int midi_register_handler(midi_context_t *ctx, int type, midi_handler_fn fn, void *data);

/* Function: midi_unregister_handler
 * Purpose: Unregister handler for specific MIDI event type
 * Parameters: ctx (MIDI context), type (event type)
 * Returns: 0 on success
 */
int midi_unregister_handler(midi_context_t *ctx, int type);

/* Function: midi_set_cc_mapping
 * Purpose: Map MIDI CC to plugin parameter ID
 * Parameters: ctx (MIDI context), cc (controller number), param_id (parameter ID)
 * Returns: 0 on success, negative on invalid CC number
 */
int midi_set_cc_mapping(midi_context_t *ctx, int cc, int param_id);

/* --- Plugin System --- */

#define MAX_PLUGINS 16

typedef struct {
    void *handle;
    char *path;
    char *name;
    int version;
    plugin_instance_t *desc;
} plugin_instance_t_struct;

typedef struct {
    plugin_instance_t_struct *plugins;
    int capacity;
    int count;
    int current_idx;
} plugin_manager_t;

/* Function: plugin_init
 * Purpose: Initialize plugin manager
 * Parameters: mgr (plugin manager), capacity (max plugins to hold)
 * Returns: 0 on success, negative on allocation failure
 */
int plugin_init(plugin_manager_t *mgr, int capacity);

/* Function: plugin_load
 * Purpose: Load a plugin from shared library file
 * Parameters: mgr (plugin manager), path (path to .so file)
 * Returns: plugin index on success, negative on failure
 */
int plugin_load(plugin_manager_t *mgr, const char *path);

/* Function: plugin_unload
 * Purpose: Unload plugin and free resources
 * Parameters: mgr (plugin manager), idx (plugin index)
 * Returns: 0 on success, negative on failure
 */
int plugin_unload(plugin_manager_t *mgr, int idx);

/* Function: plugin_reload
 * Purpose: Hot-swap plugin reload (unload and load again)
 * Parameters: mgr (plugin manager), idx (plugin index to reload)
 * Returns: 0 on success, negative on failure
 */
int plugin_reload(plugin_manager_t *mgr, int idx);

/* Function: plugin_get_current
 * Purpose: Get currently active plugin instance
 * Parameters: mgr (plugin manager)
 * Returns: pointer to current plugin, NULL if none loaded
 */
plugin_instance_t_struct *plugin_get_current(plugin_manager_t *mgr);

/* Function: plugin_next
 * Purpose: Switch to next plugin (wraps around)
 * Parameters: mgr (plugin manager)
 * Returns: 0 on success
 */
int plugin_next(plugin_manager_t *mgr);

/* Function: plugin_prev
 * Purpose: Switch to previous plugin (wraps around)
 * Parameters: mgr (plugin manager)
 * Returns: 0 on success
 */
int plugin_prev(plugin_manager_t *mgr);

/* Function: plugin_select
 * Purpose: Select a specific plugin by index
 * Parameters: mgr (plugin manager), idx (plugin slot index)
 * Returns: 0 on success, negative on invalid index
 */
int plugin_select(plugin_manager_t *mgr, int idx);

/* Function: plugin_cleanup
 * Purpose: Release all plugin resources and manager
 * Parameters: mgr (plugin manager)
 * Returns: 0 on success
 */
int plugin_cleanup(plugin_manager_t *mgr);

/* --- Audio Graph (DSP pipeline) --- */

#define REVERB_COMB_COUNT 4
#define REVERB_ALLPASS_COUNT 2
#define PITCH_HISTORY_SIZE 1024

typedef struct {
    float *buffer;
    int delay;
    int index;
    float feedback;
} reverb_comb_t;

typedef struct {
    float *buffer;
    int delay;
    int index;
    float feedback;
} reverb_allpass_t;

typedef struct {
    int enabled;
    float wet_level;
    float dry_level;
    reverb_comb_t combs[REVERB_COMB_COUNT];
    reverb_allpass_t allpasses[REVERB_ALLPASS_COUNT];
    float sample_rate;
} reverb_processor_t;

typedef struct {
    float amount;
    float *history_buffer;
    int history_index;
    float read_pos;
    float sample_rate;
} pitch_mod_t;

typedef struct {
    plugin_manager_t *plugin_mgr;
    audio_context_t audio;
    float *temp_buffer;
    int frames_per_buffer;
    reverb_processor_t reverb;
    pitch_mod_t pitch_mod;
} audio_graph_t;

/* Function: audio_graph_init
 * Purpose: Initialize audio graph with ALSA device and plugin manager
 * Parameters: graph (audio graph), mgr (plugin manager), device (ALSA device name)
 * Returns: 0 on success, negative on failure
 */
int audio_graph_init(audio_graph_t *graph, plugin_manager_t *mgr, const char *device);

/* Function: audio_graph_process
 * Purpose: Process one buffer of audio through current plugin and output
 * Parameters: graph (audio graph)
 * Returns: 0 on success
 */
int audio_graph_process(audio_graph_t *graph);

/* Function: audio_graph_cleanup
 * Purpose: Release audio graph and ALSA resources
 * Parameters: graph (audio graph)
 * Returns: 0 on success
 */
int audio_graph_cleanup(audio_graph_t *graph);

/* Function: audio_graph_set_reverb
 * Purpose: Set reverb intensity (0.0 to 1.0)
 * Parameters: graph (audio graph), level (reverb amount)
 */
void audio_graph_set_reverb(audio_graph_t *graph, float level);

/* Function: audio_graph_set_pitch_mod
 * Purpose: Set pitch modulation from CC 01 (mod wheel)
 * Parameters: graph (audio graph), value (0-127 from CC01)
 */
void audio_graph_set_pitch_mod(audio_graph_t *graph, int value);

/* Function: audio_graph_get_pitch_mod
 * Purpose: Get current pitch modulation amount (-1.0 to 1.0)
 * Parameters: graph (audio graph)
 * Returns: pitch modulation amount in semitones
 */
float audio_graph_get_pitch_mod(audio_graph_t *graph);

extern audio_graph_t *g_audio_graph;

/* --- Mapping Loader --- */

#define MAX_MAPPINGS 16

typedef struct {
    void *handle;
    char *path;
    char *name;
} mapping_instance_t;

typedef struct {
    mapping_instance_t *mappings;
    int capacity;
    int count;
    int current_idx;
    int loaded;
} mapping_manager_t;

/* Function: mapping_init
 * Purpose: Initialize mapping manager
 * Parameters: mgr (mapping manager), capacity (max mappings)
 * Returns: 0 on success, negative on allocation failure
 */
int mapping_init(mapping_manager_t *mgr, int capacity);

/* Function: mapping_cleanup
 * Purpose: Cleanup mapping manager and unload all mappings
 * Parameters: mgr (mapping manager)
 * Returns: 0 on success
 */
int mapping_cleanup(mapping_manager_t *mgr);

/* Function: mapping_load
 * Purpose: Load a mapping preset from shared library file
 * Parameters: mgr (mapping manager), path (path to .so file)
 * Returns: mapping index on success, negative on failure
 */
int mapping_load(mapping_manager_t *mgr, const char *path);

/* Function: mapping_activate
 * Purpose: Activate a mapping preset
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager), idx (mapping index)
 * Returns: 0 on success, negative on failure
 */
int mapping_activate(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins, int idx);

/* Function: mapping_reload
 * Purpose: Hot-swap mapping reload (unload and load again)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager), idx (mapping index)
 * Returns: 0 on success, negative on failure
 */
int mapping_reload(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins, int idx);

/* Function: mapping_next
 * Purpose: Switch to next mapping preset (circular)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager)
 * Returns: 0 on success, negative on failure
 */
int mapping_next(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins);

/* Function: mapping_prev
 * Purpose: Switch to previous mapping preset (circular)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager)
 * Returns: 0 on success, negative on failure
 */
int mapping_prev(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins);

/* Function: mapping_select
 * Purpose: Select a specific mapping by index
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager), idx (mapping slot index)
 * Returns: 0 on success, negative on invalid index
 */
int mapping_select(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins, int idx);

/* Function: mapping_get_current
 * Purpose: Get currently active mapping
 * Parameters: mgr (mapping manager)
 * Returns: Pointer to current mapping instance or NULL
 */
mapping_instance_t *mapping_get_current(mapping_manager_t *mgr);

/* Function: mapping_get_name_by_idx
 * Purpose: Get mapping name by index
 * Parameters: mgr (mapping manager), idx (mapping index)
 * Returns: Mapping name or NULL
 */
const char *mapping_get_name_by_idx(mapping_manager_t *mgr, int idx);

#endif /* DAW_H */