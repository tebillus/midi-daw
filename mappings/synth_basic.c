/* Synth Basic Mapping - Standard synthesizer CC mappings
 *
 * CC Mappings:
 *   CC1  (Mod Wheel)    -> modulation
 *   CC7  (Volume)       -> volume
 *   CC74 (Filter Cutoff)-> cutoff
 *   CC71 (Resonance)    -> resonance
 *   CC73 (Attack)       -> attack
 *   CC72 (Release)      -> release
 *   CC91 (Reverb Send)  -> reverb
 *
 * PC Mappings:
 *   PC0  -> Oscillator plugin
 *   PC1  -> Fluidsynth plugin
 */

#include "../mappings/mapping_common.h"
#include "../src/midi_input.h"
#include "../src/plugin_system.h"
#include "../src/audio_graph.h"

const char *mapping_get_name(void)
{
    return "Synth Basic";
}

int mapping_get_api_version(void)
{
    return MAPPING_API_VERSION;
}

static void handle_cc_synth(const snd_seq_event_t *ev, void *user_data)
{
    plugin_manager_t *plugins = (plugin_manager_t *)user_data;
    plugin_instance_t_struct *plugin = plugin_get_current(plugins);
    int channel = ev->data.control.channel;
    int cc = ev->data.control.param;
    int value = ev->data.control.value;

    switch (cc) {
        case 1:
            if (g_audio_graph) {
                audio_graph_set_pitch_mod(g_audio_graph, value);
                float pitch_amount = audio_graph_get_pitch_mod(g_audio_graph);
                if (plugin && plugin->desc->vtable.handle_pitch_mod) {
                    plugin->desc->vtable.handle_pitch_mod(plugin->desc, pitch_amount);
                }
            }
            break;
        case 70:
            if (g_audio_graph) {
                audio_graph_set_reverb(g_audio_graph, value / 127.0f);
            }
            break;
        default:
            if (plugin && plugin->desc->vtable.handle_cc) {
                plugin->desc->vtable.handle_cc(plugin->desc, channel, cc, value);
            }
            break;
    }
}

static void handle_pc_synth(const snd_seq_event_t *ev, void *user_data)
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

    midi_register_handler(midi, SND_SEQ_EVENT_CONTROLLER, handle_cc_synth, plugins);
    midi_register_handler(midi, SND_SEQ_EVENT_PGMCHANGE, handle_pc_synth, plugins);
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
