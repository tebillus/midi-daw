/* Audio Graph Implementation
 *
 * Coordinates plugin audio processing and buffer management.
 * Implements Schroeder reverb algorithm with parallel comb filters
 * and series all-pass filters for natural-sounding reverberation.
 */

#include "audio_graph.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define AUDIO_FRAMES 128

static const int COMB_DELAYS[REVERB_COMB_COUNT] = { 1116, 1188, 1277, 1356 };
static const int ALLPASS_DELAYS[REVERB_ALLPASS_COUNT] = { 556, 441 };

audio_graph_t *g_audio_graph = NULL;

/* Function: pitch_mod_init
 * Purpose: Initialize pitch modulation with history buffer
 * Parameters: pitch (pitch mod), sample_rate (audio sample rate)
 */
static void pitch_mod_init(pitch_mod_t *pitch, float sample_rate)
{
    pitch->amount = 0.0f;
    pitch->history_buffer = calloc(PITCH_HISTORY_SIZE, sizeof(float));
    pitch->history_index = 0;
    pitch->read_pos = 0.0f;
    pitch->sample_rate = sample_rate;
}

/* Function: pitch_mod_cleanup
 * Purpose: Release pitch modulation history buffer
 * Parameters: pitch (pitch mod)
 */
static void pitch_mod_cleanup(pitch_mod_t *pitch)
{
    if (pitch->history_buffer) {
        free(pitch->history_buffer);
        pitch->history_buffer = NULL;
    }
}

/* Function: pitch_mod_process
 * Purpose: Apply pitch shift to stereo buffer using resampling
 * Parameters: pitch (pitch mod), buffer (stereo buffer), frames (sample count)
 *
 * Uses linear interpolation resampling to shift pitch.
 * Positive amount = pitch up (faster playback rate)
 * Negative amount = pitch down (slower playback rate)
 */
static void pitch_mod_process(pitch_mod_t *pitch, float *buffer, int frames)
{
    if (!pitch->history_buffer) {
        return;
    }

    if (pitch->amount > -0.01f && pitch->amount < 0.01f) {
        return;
    }

    float speed = powf(2.0f, pitch->amount / 12.0f);

    for (int i = 0; i < frames * 2; i++) {
        int idx1 = (int)pitch->read_pos;
        int idx2 = (idx1 + 1) % PITCH_HISTORY_SIZE;
        float frac = pitch->read_pos - idx1;

        float sample1 = pitch->history_buffer[idx1];
        float sample2 = pitch->history_buffer[idx2];
        float output_sample = sample1 + (sample2 - sample1) * frac;

        pitch->history_buffer[pitch->history_index] = buffer[i];
        pitch->history_index = (pitch->history_index + 1) % PITCH_HISTORY_SIZE;

        buffer[i] = output_sample;

        pitch->read_pos += speed;
        if (pitch->read_pos >= PITCH_HISTORY_SIZE) {
            pitch->read_pos -= PITCH_HISTORY_SIZE;
        } else if (pitch->read_pos < 0.0f) {
            pitch->read_pos += PITCH_HISTORY_SIZE;
        }
    }
}
/* Function: reverb_comb_init
 * Purpose: Initialize comb filter with delay and feedback
 * Parameters: comb (comb filter), delay_samples (buffer size), feedback (feedback coefficient)
 */
static void reverb_comb_init(reverb_comb_t *comb, int delay_samples)
{
    comb->delay = delay_samples;
    comb->buffer = calloc(delay_samples, sizeof(float));
    comb->index = 0;
    comb->feedback = 0.75f;
}

/* Function: reverb_comb_process
 * Purpose: Process audio through comb filter
 * Parameters: comb (comb filter), input (input buffer), output (output buffer), frames (sample count)
 *
 * Comb filter math: y[n] = x[n-delay] + feedback * y[n-delay]
 * Creates resonant peaks at frequencies: fs / (2 * delay * k) for k=1,2,3...
 * This gives the characteristic "comb" frequency response.
 */
static void reverb_comb_process(reverb_comb_t *comb, float *input, float *output, int frames)
{
    for (int i = 0; i < frames; i++) {
        float read = comb->buffer[comb->index];
        comb->buffer[comb->index] = input[i] + read * comb->feedback;
        comb->index = (comb->index + 1) % comb->delay;
        output[i] = read;
    }
}

/* Function: reverb_allpass_init
 * Purpose: Initialize all-pass filter with delay and feedback
 * Parameters: ap (all-pass filter), delay_samples (buffer size), feedback (feedback coefficient)
 */
static void reverb_allpass_init(reverb_allpass_t *ap, int delay_samples)
{
    ap->delay = delay_samples;
    ap->buffer = calloc(delay_samples, sizeof(float));
    ap->index = 0;
    ap->feedback = 0.7f;
}

/* Function: reverb_allpass_process
 * Purpose: Process audio through all-pass filter
 * Parameters: ap (all-pass filter), input (input buffer), output (output buffer), frames (sample count)
 *
 * All-pass math: y[n] = -g * x[n] + x[n-delay] + g * y[n-delay]
 * Where g is feedback coefficient. This preserves frequency response
 * while adding phase-dependent delay for diffusion.
 */
static void reverb_allpass_process(reverb_allpass_t *ap, float *input, float *output, int frames)
{
    for (int i = 0; i < frames; i++) {
        float read = ap->buffer[ap->index];
        float feedback_sample = input[i] + read * ap->feedback;
        ap->buffer[ap->index] = feedback_sample;
        ap->index = (ap->index + 1) % ap->delay;
        output[i] = read - feedback_sample * ap->feedback;
    }
}

/* Function: reverb_comb_cleanup
 * Purpose: Release comb filter resources
 * Parameters: comb (comb filter)
 */
static void reverb_comb_cleanup(reverb_comb_t *comb)
{
    if (comb->buffer) {
        free(comb->buffer);
        comb->buffer = NULL;
    }
}

/* Function: reverb_allpass_cleanup
 * Purpose: Release all-pass filter resources
 * Parameters: ap (all-pass filter)
 */
static void reverb_allpass_cleanup(reverb_allpass_t *ap)
{
    if (ap->buffer) {
        free(ap->buffer);
        ap->buffer = NULL;
    }
}

/* Function: audio_graph_init
 * Purpose: Initialize audio graph with plugin manager and audio backend
 * Parameters: graph (audio graph), mgr (plugin manager), audio (audio context)
 * Returns: 0 on success, negative on allocation failure
 */
int audio_graph_init(audio_graph_t *graph, plugin_manager_t *mgr, audio_context_t *audio)
{
    graph->temp_buffer = calloc(AUDIO_FRAMES * 2, sizeof(float));
    if (!graph->temp_buffer) {
        return -1;
    }

    graph->plugin_mgr = mgr;
    graph->audio = audio;
    graph->frames_per_buffer = AUDIO_FRAMES;

    graph->reverb.enabled = 0;
    graph->reverb.wet_level = 0.0f;
    graph->reverb.dry_level = 1.0f;
    graph->reverb.sample_rate = 48000.0f;

    pitch_mod_init(&graph->pitch_mod, 48000.0f);

    for (int i = 0; i < REVERB_COMB_COUNT; i++) {
        reverb_comb_init(&graph->reverb.combs[i], COMB_DELAYS[i]);
    }

    for (int i = 0; i < REVERB_ALLPASS_COUNT; i++) {
        reverb_allpass_init(&graph->reverb.allpasses[i], ALLPASS_DELAYS[i]);
    }

    return 0;
}

/* Function: apply_schroeder_reverb
 * Purpose: Apply Schroeder reverb algorithm to audio buffer
 * Parameters: graph (audio graph), buffer (stereo buffer), frames (sample count)
 *
 * Schroeder architecture:
 * 1. Parallel comb filters with different delays create frequency-dependent
 *    decay and early reflections. Each comb has unique resonant frequencies.
 * 2. Outputs of combs are summed (equal-power combination).
 * 3. Summed signal passes through series all-pass filters for diffusion,
 *    which smears the sound while preserving spectral balance.
 * 4. Wet/dry mixing combines processed and original signals.
 */
static void apply_schroeder_reverb(audio_graph_t *graph, float *buffer, int frames)
{
    if (!graph->reverb.enabled) {
        return;
    }

    float combs_out[REVERB_COMB_COUNT][AUDIO_FRAMES];
    float comb_sum[AUDIO_FRAMES];

    for (int i = 0; i < frames; i++) {
        comb_sum[i] = 0.0f;
    }

    for (int c = 0; c < REVERB_COMB_COUNT; c++) {
        reverb_comb_process(&graph->reverb.combs[c], buffer, combs_out[c], frames);
        for (int i = 0; i < frames; i++) {
            comb_sum[i] += combs_out[c][i] * 0.25f;
        }
    }

    float ap1_out[AUDIO_FRAMES], ap2_out[AUDIO_FRAMES];
    reverb_allpass_process(&graph->reverb.allpasses[0], comb_sum, ap1_out, frames);
    reverb_allpass_process(&graph->reverb.allpasses[1], ap1_out, ap2_out, frames);

    for (int i = 0; i < frames * 2; i++) {
        float wet = ap2_out[i % frames] * graph->reverb.wet_level;
        float dry = buffer[i] * graph->reverb.dry_level;
        buffer[i] = wet + dry;
    }
}

/* Function: audio_graph_process
 * Purpose: Process audio frame through current plugin and apply reverb
 * Parameters: graph (audio graph), output (int32 output buffer)
 * Returns: 0 on success
 */
int audio_graph_process(audio_graph_t *graph, int32_t *output)
{
    int frames = graph->frames_per_buffer;

    memset(graph->temp_buffer, 0, frames * 2 * sizeof(float));

    plugin_instance_t_struct *plugin = plugin_get_current(graph->plugin_mgr);

    if (plugin && plugin->desc && plugin->desc->vtable.process) {
        plugin->desc->vtable.process(plugin->desc, graph->temp_buffer, frames);
    }

    apply_schroeder_reverb(graph, graph->temp_buffer, frames);
    pitch_mod_process(&graph->pitch_mod, graph->temp_buffer, frames);

    for (int i = 0; i < frames * 2; i++) {
        float sample = graph->temp_buffer[i];
        if (sample > 1.0f) sample = 1.0f;
        if (sample < -1.0f) sample = -1.0f;
        output[i] = (int32_t)(sample * 2147483647.0f);
    }

    return 0;
}

/* Function: audio_graph_cleanup
 * Purpose: Release audio graph resources including reverb filters
 * Parameters: graph (audio graph)
 * Returns: 0 on success
 */
int audio_graph_cleanup(audio_graph_t *graph)
{
    if (graph->temp_buffer) {
        free(graph->temp_buffer);
        graph->temp_buffer = NULL;
    }

    for (int i = 0; i < REVERB_COMB_COUNT; i++) {
        reverb_comb_cleanup(&graph->reverb.combs[i]);
    }

    for (int i = 0; i < REVERB_ALLPASS_COUNT; i++) {
        reverb_allpass_cleanup(&graph->reverb.allpasses[i]);
    }

    pitch_mod_cleanup(&graph->pitch_mod);

    return 0;
}

/* Function: audio_graph_set_reverb
 * Purpose: Set reverb intensity and enable/disable reverb
 * Parameters: graph (audio graph), level (reverb amount 0.0 to 1.0)
 *
 * At level 0: reverb disabled, dry signal only.
 * At higher levels: wet signal increases while dry decreases for balance.
 * The wet/dry ratio follows: wet = level * 0.6, dry = 1.0 - level * 0.4
 */
void audio_graph_set_reverb(audio_graph_t *graph, float level)
{
    if (level < 0.0f) level = 0.0f;
    if (level > 1.0f) level = 1.0f;

    graph->reverb.wet_level = level * 0.6f;
    graph->reverb.dry_level = 1.0f - level * 0.4f;

    graph->reverb.enabled = (level > 0.001f) ? 1 : 0;
}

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
void audio_graph_set_pitch_mod(audio_graph_t *graph, int value)
{
    if (value < 0) value = 0;
    if (value > 127) value = 127;

    float normalized = (float)value / 127.0f;
    graph->pitch_mod.amount = (normalized - 0.5f) * 2.0f;
}

/* Function: audio_graph_get_pitch_mod
 * Purpose: Get current pitch modulation amount
 * Parameters: graph (audio graph)
 * Returns: pitch modulation amount in semitones (-1.0 to 1.0)
 */
float audio_graph_get_pitch_mod(audio_graph_t *graph)
{
    return graph->pitch_mod.amount;
}
