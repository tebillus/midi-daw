/* Audio Graph - Plugin audio processing pipeline
 *
 * This module coordinates audio generation by calling the active plugin's
 * process() function. It handles buffer management and float/int conversion.
 * Includes Schroeder reverb implementation with comb and all-pass filters.
 */

#ifndef AUDIO_GRAPH_H
#define AUDIO_GRAPH_H

#include "audio_backend.h"
#include "plugin_system.h"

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
    audio_context_t *audio;
    float *temp_buffer;
    int frames_per_buffer;
    reverb_processor_t reverb;
    pitch_mod_t pitch_mod;
} audio_graph_t;

/* Function: audio_graph_init
 * Purpose: Initialize audio graph
 * Parameters: graph (audio graph), mgr (plugin manager), audio (audio context)
 * Returns: 0 on success, negative on allocation failure
 */
int audio_graph_init(audio_graph_t *graph, plugin_manager_t *mgr, audio_context_t *audio);

/* Function: audio_graph_process
 * Purpose: Process one buffer of audio through current plugin
 * Parameters: graph (audio graph), output (output buffer)
 * Returns: 0 on success
 */
int audio_graph_process(audio_graph_t *graph, int32_t *output);

/* Function: audio_graph_cleanup
 * Purpose: Release audio graph resources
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
 *
 * CC 01 range is 0-127. For pitch modulation:
 *   0-63: negative pitch shift (downward)
 *   64: no pitch shift (center)
 *   65-127: positive pitch shift (upward)
 * Maps to approximately +/- 1 octave range.
 */
void audio_graph_set_pitch_mod(audio_graph_t *graph, int value);

/* Function: audio_graph_get_pitch_mod
 * Purpose: Get current pitch modulation amount (-1.0 to 1.0)
 * Parameters: graph (audio graph)
 * Returns: pitch modulation amount in semitones
 */
float audio_graph_get_pitch_mod(audio_graph_t *graph);

extern audio_graph_t *g_audio_graph;

#endif /* AUDIO_GRAPH_H */