/* Audio Graph Implementation
 *
 * Coordinates plugin audio processing and buffer management.
 */

#include "audio_graph.h"
#include <stdlib.h>
#include <string.h>

#define AUDIO_FRAMES 128

/* Function: audio_graph_init
 * Purpose: Initialize audio graph with plugin manager and audio backend
 * Parameters: graph (audio graph), mgr (plugin manager), audio (audio context)
 * Returns: 0 on success, negative on allocation failure
 */
int audio_graph_init(audio_graph_t *graph, plugin_manager_t *mgr, audio_context_t *audio)
{
    /* Allocate temporary buffer for float samples */
    graph->temp_buffer = calloc(AUDIO_FRAMES * 2, sizeof(float));
    if (!graph->temp_buffer) {
        return -1;
    }

    /* Store references */
    graph->plugin_mgr = mgr;
    graph->audio = audio;
    graph->frames_per_buffer = AUDIO_FRAMES;

    return 0;
}

/* Function: audio_graph_process
 * Purpose: Process audio frame through current plugin and convert to int32
 * Parameters: graph (audio graph), output (int32 output buffer)
 * Returns: 0 on success
 */
int audio_graph_process(audio_graph_t *graph, int32_t *output)
{
    int frames = graph->frames_per_buffer;

    /* Clear temp buffer (silence) */
    memset(graph->temp_buffer, 0, frames * 2 * sizeof(float));

    /* Get current plugin */
    plugin_instance_t_struct *plugin = plugin_get_current(graph->plugin_mgr);

    /* Call plugin process if loaded */
    if (plugin && plugin->desc && plugin->desc->vtable.process) {
        plugin->desc->vtable.process(plugin->desc, graph->temp_buffer, frames);
    }

    /* Convert float to int32 and write to output */
    /* Scale: float -1.0 to 1.0 -> int32 -2147483648 to 2147483647 */
    for (int i = 0; i < frames * 2; i++) {
        float sample = graph->temp_buffer[i];
        if (sample > 1.0f) sample = 1.0f;
        if (sample < -1.0f) sample = -1.0f;
        output[i] = (int32_t)(sample * 2147483647.0f);
    }

    return 0;
}

/* Function: audio_graph_cleanup
 * Purpose: Release audio graph resources
 * Parameters: graph (audio graph)
 * Returns: 0 on success
 */
int audio_graph_cleanup(audio_graph_t *graph)
{
    if (graph->temp_buffer) {
        free(graph->temp_buffer);
        graph->temp_buffer = NULL;
    }
    return 0;
}
