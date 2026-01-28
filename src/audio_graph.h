/* Audio Graph - Plugin audio processing pipeline
 *
 * This module coordinates audio generation by calling the active plugin's
 * process() function. It handles buffer management and float/int conversion.
 */

#ifndef AUDIO_GRAPH_H
#define AUDIO_GRAPH_H

#include "audio_backend.h"
#include "plugin_system.h"

/* Audio graph structure
 *
 * Manages the connection between plugin system and audio output.
 */
typedef struct {
    plugin_manager_t *plugin_mgr; /* Reference to plugin manager */
    audio_context_t *audio;      /* Reference to audio backend */
    float *temp_buffer;           /* Temporary buffer for float samples */
    int frames_per_buffer;        /* Frames per processing cycle */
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

#endif /* AUDIO_GRAPH_H */