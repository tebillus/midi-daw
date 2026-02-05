/* Drums Basic Mapping - Drum-focused CC mappings
 *
 * CC Mappings:
 *   CC1  (Mod Wheel)    -> swing/timing
 *   CC7  (Volume)       -> master volume
 *   CC10 (Pan)          -> pan
 *   CC11 (Expression)   -> velocity sensitivity
 *   CC71 (Resonance)    -> decay adjustment
 *   CC91 (Reverb)       -> reverb send
 *   CC93 (Chorus)       -> chorus send
 *
 * PC Mappings:
 *   PC0  -> Oscillator (kick/snare variations)
 *   PC1  -> Fluidsynth (drum kits)
 */

#include "../mappings/mapping_common.h"
#include "../src/midi_input.h"
#include "../src/plugin_system.h"

const char *mapping_get_name(void)
{
    return "Drums Basic";
}

int mapping_get_api_version(void)
{
    return MAPPING_API_VERSION;
}

static void handle_cc_drums(const snd_seq_event_t *ev, void *user_data)
{
    plugin_manager_t *plugins = (plugin_manager_t *)user_data;
    plugin_instance_t_struct *plugin = plugin_get_current(plugins);
    int channel = ev->data.control.channel;
    int cc = ev->data.control.param;
    int value = ev->data.control.value;

    if (!plugin || !plugin->desc->vtable.handle_cc) return;

    plugin->desc->vtable.handle_cc(plugin->desc, channel, cc, value);
}

static void handle_pc_drums(const snd_seq_event_t *ev, void *user_data)
{
    plugin_manager_t *plugins = (plugin_manager_t *)user_data;
    int pc = ev->data.control.value;

    if (pc >= 0 && pc < 16) {
        plugin_select(plugins, pc);
    }
}

int mapping_apply(void *midi_ptr, void *plugins_ptr)
{
    midi_context_t *midi = (midi_context_t *)midi_ptr;
    plugin_manager_t *plugins = (plugin_manager_t *)plugins_ptr;

    midi_register_handler(midi, SND_SEQ_EVENT_CONTROLLER, handle_cc_drums, plugins);
    midi_register_handler(midi, SND_SEQ_EVENT_PGMCHANGE, handle_pc_drums, plugins);
    return 0;
}

int mapping_unapply(void *midi_ptr)
{
    midi_context_t *midi = (midi_context_t *)midi_ptr;

    if (midi) {
        midi_unregister_handler(midi, SND_SEQ_EVENT_CONTROLLER);
        midi_unregister_handler(midi, SND_SEQ_EVENT_PGMCHANGE);
    }
    return 0;
}
