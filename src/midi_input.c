/* MIDI Input Implementation for ALSA Sequencer
 *
 * Handles MIDI event processing using dispatch tables.
 */

#include "midi_input.h"
#include "audio_graph.h"
#include <stdlib.h>
#include <string.h>

#define MIDI_CLIENT 20  /* MPK88 client ID */
#define MIDI_PORT 0    /* Port on MPK88 */

/* Function: midi_init
 * Purpose: Initialize ALSA sequencer MIDI input and subscribe to MPK88
 * Parameters: ctx (pointer to MIDI context)
 * Returns: 0 on success, negative on failure
 */
int midi_init(midi_context_t *ctx)
{
    int err;

    /* Clear all handler pointers and data */
    for (int i = 0; i < MAX_MIDI_HANDLERS; i++) {
        ctx->handlers[i] = NULL;
        ctx->handler_data[i] = NULL;
    }

    /* Clear CC mapping */
    memset(ctx->cc_mapping, 0, sizeof(ctx->cc_mapping));

    /* Open ALSA sequencer for both input and output */
    err = snd_seq_open(&ctx->handle, "default", SND_SEQ_OPEN_DUPLEX, 0);
    if (err < 0) {
        return -1;
    }

    /* Set client name */
    err = snd_seq_set_client_name(ctx->handle, "midi-daw");
    if (err < 0) {
        snd_seq_close(ctx->handle);
        return -1;
    }

    /* Create input port */
    snd_seq_port_info_t *port_info;
    snd_seq_port_info_alloca(&port_info);
    snd_seq_port_info_set_name(port_info, "input");
    snd_seq_port_info_set_capability(port_info, SND_SEQ_PORT_CAP_WRITE | SND_SEQ_PORT_CAP_SUBS_WRITE);
    snd_seq_port_info_set_type(port_info, SND_SEQ_PORT_TYPE_MIDI_GENERIC);

    err = snd_seq_create_port(ctx->handle, port_info);
    if (err < 0) {
        snd_seq_close(ctx->handle);
        return -1;
    }

    ctx->input_port = snd_seq_port_info_get_port(port_info);

    /* Subscribe to MPK88 output (client 20, port 0) */
    snd_seq_port_subscribe_t *subscription;
    snd_seq_port_subscribe_alloca(&subscription);

    ctx->source_addr.client = MIDI_CLIENT;
    ctx->source_addr.port = MIDI_PORT;
    snd_seq_addr_t dest_addr;
    dest_addr.client = snd_seq_client_id(ctx->handle);
    dest_addr.port = ctx->input_port;

    snd_seq_port_subscribe_set_sender(subscription, &ctx->source_addr);
    snd_seq_port_subscribe_set_dest(subscription, &dest_addr);
    snd_seq_port_subscribe_set_exclusive(subscription, 0);
    snd_seq_port_subscribe_set_time_update(subscription, 0);
    snd_seq_port_subscribe_set_time_real(subscription, 0);

    err = snd_seq_subscribe_port(ctx->handle, subscription);
    if (err < 0) {
        snd_seq_close(ctx->handle);
        return -1;
    }

    return 0;
}

/* Function: midi_process
 * Purpose: Process incoming MIDI events using dispatch table
 * Parameters: ctx (MIDI context)
 * Returns: 0 on success
 */
int midi_process(midi_context_t *ctx)
{
    int err;

    /* Check for pending events */
    int num = snd_seq_event_input_pending(ctx->handle, 1);
    if (num <= 0) {
        return 0;
    }

    /* Process all available events */
    while (num > 0) {
        snd_seq_event_t *ev;

        err = snd_seq_event_input(ctx->handle, &ev);
        if (err < 0) {
            break;
        }

        /* Dispatch event using registered handler (data-driven, no switch) */
        int event_type = ev->type;
        if (event_type >= 0 && event_type < MAX_MIDI_HANDLERS && ctx->handlers[event_type]) {
            ctx->handlers[event_type](ev, ctx->handler_data[event_type]);
        }

        /* Free event */
        snd_seq_free_event(ev);
        num--;
    }

    return 0;
}

/* Function: midi_cleanup
 * Purpose: Release ALSA sequencer resources
 * Parameters: ctx (MIDI context)
 * Returns: 0 on success
 */
int midi_cleanup(midi_context_t *ctx)
{
    if (ctx->handle) {
        snd_seq_close(ctx->handle);
        ctx->handle = NULL;
    }
    return 0;
}

/* Function: midi_register_handler
 * Purpose: Register a handler function for specific MIDI event type
 * Parameters: ctx (MIDI context), type (event type), fn (handler function), data (user data)
 * Returns: 0 on success, negative on invalid event type
 */
int midi_register_handler(midi_context_t *ctx, int type, midi_handler_fn fn, void *data)
{
    if (type < 0 || type >= MAX_MIDI_HANDLERS) {
        return -1;
    }

    ctx->handlers[type] = fn;
    ctx->handler_data[type] = data;
    return 0;
}

/* Function: midi_unregister_handler
 * Purpose: Unregister handler for specific MIDI event type
 * Parameters: ctx (MIDI context), type (event type)
 * Returns: 0 on success
 */
int midi_unregister_handler(midi_context_t *ctx, int type)
{
    if (type < 0 || type >= MAX_MIDI_HANDLERS) {
        return -1;
    }

    ctx->handlers[type] = NULL;
    ctx->handler_data[type] = NULL;
    return 0;
}

/* Function: midi_set_cc_mapping
 * Purpose: Map MIDI CC number to plugin parameter ID
 * Parameters: ctx (MIDI context), cc (controller number 0-127), param_id (parameter ID)
 * Returns: 0 on success, negative on invalid CC number
 */
int midi_set_cc_mapping(midi_context_t *ctx, int cc, int param_id)
{
    if (cc < 0 || cc > 127) {
        return -1;
    }

    ctx->cc_mapping[cc] = param_id;
    return 0;
}