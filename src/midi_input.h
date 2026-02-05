/* MIDI Input - ALSA Sequencer wrapper
 *
 * This module handles MIDI input from ALSA sequencer. Subscribe to client 20 (MPK88)
 * dispatch events using dispatch tables (data-driven), and route to audio plugins.
 *
 * MIDI Event Handling:
 * - Channel 0: Main keyboard (note on/off, control change)
 * - Channel 9: Drum pads and other controls
 * - No switching statements; dispatch table for event types
 */

#ifndef MIDI_INPUT_H
#define MIDI_INPUT_H

#include <alsa/asoundlib.h>

#define MAX_MIDI_HANDLERS 256

/* Forward declaration for audio graph */
struct audio_graph;

/* MIDI handler callback function type */
typedef void (*midi_handler_fn)(const snd_seq_event_t *ev, void *user_data);

/* MIDI context structure
 *
 * Maintains ALSA sequencer connection and dispatch tables for MIDI events.
 * Avoids branching by using data-driven dispatch tables.
 */
typedef struct {
    snd_seq_t *handle;          /* ALSA sequencer handle */
    int input_port;             /* Our sequencer input port */
    snd_seq_addr_t source_addr; /* Source MIDI device: 20:0 (client 20, port 0, MPK88) */

    /* Event dispatch tables (data-driven, no switch statements) */
    midi_handler_fn handlers[MAX_MIDI_HANDLERS];
    void *handler_data[MAX_MIDI_HANDLERS];

    /* Control change routing table from midimap-mpk.txt
     * Maps CC numbers to parameter IDs in active plugin
     */
    int cc_mapping[128];
} midi_context_t;

/* Function: midi_init
 * Purpose: Initialize ALSA sequencer MIDI input
 *          Subscribes to client 20 (MPK88) at port 0
 * Parameters: ctx (pointer to MIDI context)
 * Returns: 0 on success, negative on failure
 */
int midi_init(midi_context_t *ctx);

/* Function: midi_process
 * Purpose: Process incoming MIDI events from sequencer
 * Parameters: ctx (MIDI context)
 * Returns: 0 on success
 *
 * Polls for events and dispatches via registered handlers.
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

#endif /* MIDI_INPUT_H */