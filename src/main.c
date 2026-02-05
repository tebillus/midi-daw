/* Main - DAW application entry point and control loop
 *
 * This file initializes all subsystems (audio, MIDI, plugin loader) and
 * runs the main processing loop. Keyboard input is handled for plugin
 * switching and control.
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <alsa/asoundlib.h>
#include <termios.h>
#include <fcntl.h>

#include "audio_backend.h"
#include "midi_input.h"
#include "plugin_system.h"
#include "audio_graph.h"
#include "mapping_loader.h"

/* Audio buffer size */
#define BUFFER_FRAMES 128

/* Running state */
static int running = 1;

/* Function: handle_signal
 * Purpose: Handle Ctrl+C to exit cleanly
 * Parameters: sig (signal number)
 */
static void handle_signal(int sig)
{
    running = 0;
}

/* Function: setup_keyboard_nonblocking
 * Purpose: Set terminal to non-blocking input mode
 * Returns: 0 on success, negative on failure
 */
static int setup_keyboard_nonblocking(void)
{
    struct termios term;
    tcgetattr(0, &term);
    term.c_lflag &= ~ICANON;
    term.c_cc[VMIN] = 0;
    term.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &term);

    /* Set stdin to non-blocking */
    int flags = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, flags | O_NONBLOCK);

    return 0;
}

/* Function: check_keyboard
 * Purpose: Check for keyboard input without blocking
 * Returns: character code, -1 if no input
 */
static int check_keyboard(void)
{
    char ch;
    if (read(0, &ch, 1) == 1) {
        return ch;
    }
    return -1;
}

/* MIDI handler functions */

/* Function: handle_note_on
 * Purpose: Handle note on events from MIDI input
 * Parameters: ev (MIDI event), user_data (audio graph)
 */
static void handle_note_on(const snd_seq_event_t *ev, void *user_data)
{
    plugin_instance_t_struct *plugin = plugin_get_current((plugin_manager_t *)user_data);

    /* Call plugin note handler if implemented */
    if (plugin && plugin->desc && plugin->desc->vtable.handle_note) {
        plugin->desc->vtable.handle_note(plugin->desc,
                                         ev->data.note.channel,
                                         ev->data.note.note,
                                         ev->data.note.velocity);
    }
}

/* Function: handle_note_off
 * Purpose: Handle note off events from MIDI input
 * Parameters: ev (MIDI event), user_data (audio graph)
 */
static void handle_note_off(const snd_seq_event_t *ev, void *user_data)
{
    plugin_instance_t_struct *plugin = plugin_get_current((plugin_manager_t *)user_data);

    /* Call plugin note handler with velocity 0 to turn off */
    if (plugin && plugin->desc && plugin->desc->vtable.handle_note) {
        plugin->desc->vtable.handle_note(plugin->desc,
                                         ev->data.note.channel,
                                         ev->data.note.note,
                                         0);
    }
}

/* Function: handle_controller
 * Purpose: Handle control change events from MIDI input
 * Parameters: ev (MIDI event), user_data (audio graph)
 */
static void handle_controller(const snd_seq_event_t *ev, void *user_data)
{
    plugin_instance_t_struct *plugin = plugin_get_current((plugin_manager_t *)user_data);

    /* Call plugin CC handler if implemented */
    if (plugin && plugin->desc && plugin->desc->vtable.handle_cc) {
        plugin->desc->vtable.handle_cc(plugin->desc,
                                      ev->data.control.channel,
                                      ev->data.control.param,
                                      ev->data.control.value);
    }
}

int main(int argc, char **argv)
{
    /* Subsystem contexts */
    audio_context_t audio;
    midi_context_t midi;
    plugin_manager_t plugins;
    audio_graph_t graph;
    mapping_manager_t mappings;

    /* Audio output buffer */
    int32_t output_buffer[BUFFER_FRAMES * 2];

    /* Set up signal handler */
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    /* Initialize subsystems */
    printf("Initializing audio...\n");
    if (audio_init(&audio, "default") < 0) {
        fprintf(stderr, "Failed to initialize audio\n");
        return 1;
    }

    printf("Initializing MIDI...\n");
    if (midi_init(&midi) < 0) {
        fprintf(stderr, "Failed to initialize MIDI\n");
        audio_cleanup(&audio);
        return 1;
    }

    printf("Initializing plugin system...\n");
    if (plugin_init(&plugins, MAX_PLUGINS) < 0) {
        fprintf(stderr, "Failed to initialize plugin system\n");
        midi_cleanup(&midi);
        audio_cleanup(&audio);
        return 1;
    }

    printf("Initializing audio graph...\n");
    if (audio_graph_init(&graph, &plugins, &audio) < 0) {
        fprintf(stderr, "Failed to initialize audio graph\n");
        plugin_cleanup(&plugins);
        midi_cleanup(&midi);
        audio_cleanup(&audio);
        return 1;
    }
    g_audio_graph = &graph;

    /* Initialize mapping system */
    printf("Initializing mapping system...\n");
    if (mapping_init(&mappings, MAX_MAPPINGS) < 0) {
        fprintf(stderr, "Failed to initialize mapping system\n");
        audio_graph_cleanup(&graph);
        plugin_cleanup(&plugins);
        midi_cleanup(&midi);
        audio_cleanup(&audio);
        return 1;
    }

    /* Get mapping directory from environment or default */
    const char *mapping_dir = getenv("MIDI_DAW_MAPPING_DIR");
    if (!mapping_dir) {
        mapping_dir = "./mappings";
    }

    /* Load mapping presets */
    printf("Loading mapping presets...\n");

    char synth_path[512];
    snprintf(synth_path, sizeof(synth_path), "%s/synth_basic.so", mapping_dir);
    int synth_map_idx = mapping_load(&mappings, synth_path);
    if (synth_map_idx < 0) {
        printf("Warning: Could not load synth_basic mapping from %s\n", synth_path);
    } else {
        printf("Loaded synth_basic mapping at slot %d\n", synth_map_idx);
    }

    char drums_path[512];
    snprintf(drums_path, sizeof(drums_path), "%s/drums_basic.so", mapping_dir);
    int drums_map_idx = mapping_load(&mappings, drums_path);
    if (drums_map_idx < 0) {
        printf("Warning: Could not load drums_basic mapping from %s\n", drums_path);
    } else {
        printf("Loaded drums_basic mapping at slot %d\n", drums_map_idx);
    }

    /* Activate first mapping */
    if (mappings.count > 0) {
        mapping_activate(&mappings, &midi, &plugins, 0);
    }

    /* Register MIDI handlers for notes */
    midi_register_handler(&midi, SND_SEQ_EVENT_NOTEON, handle_note_on, &plugins);
    midi_register_handler(&midi, SND_SEQ_EVENT_NOTEOFF, handle_note_off, &plugins);
    /* Controller handling is now done by mapping presets */

    /* Load default plugins */
    printf("Loading plugins...\n");

    /* Get plugin directory from environment or default */
    const char *plugin_dir = getenv("MIDI_DAW_PLUGIN_DIR");
    if (!plugin_dir) {
        plugin_dir = "./plugins";
    }

    /* Try to load oscillator plugin */
    char osc_path[512];
    snprintf(osc_path, sizeof(osc_path), "%s/oscillator/oscillator.so", plugin_dir);
    int osc_idx = plugin_load(&plugins, osc_path);
    if (osc_idx < 0) {
        printf("Warning: Could not load oscillator plugin from %s\n", osc_path);
    } else {
        printf("Loaded oscillator plugin at slot %d\n", osc_idx);
    }

    /* Try to load fluidsynth plugin */
    char fluid_path[512];
    snprintf(fluid_path, sizeof(fluid_path), "%s/fluidsynth/fluidsynth.so", plugin_dir);
    int fluid_idx = plugin_load(&plugins, fluid_path);
    if (fluid_idx < 0) {
        printf("Warning: Could not load fluidsynth plugin from %s\n", fluid_path);
    } else {
        printf("Loaded fluidsynth plugin at slot %d\n", fluid_idx);
    }

    /* Set up non-blocking keyboard */
    setup_keyboard_nonblocking();

    printf("\nMIDI DAW running.\n");
    printf("  Plugins: W=oscillator, E=fluidsynth, R=reload plugin\n");
    printf("  Mappings: 1=synth_basic, 2=drums_basic, 3=next, 4=prev\n");
    printf("  Q=quit\n\n");

    /* Main processing loop */
    while (running) {
        /* Check keyboard input */
        int key = check_keyboard();

        if (key >= 0) {
            switch (key) {
                case 'q':
                case 'Q':
                case 3:  /* Ctrl+C */
                    running = 0;
                    break;

                case 'r':
                case 'R':
                    /* Reload current plugin */
                    {
                        plugin_instance_t_struct *curr = plugin_get_current(&plugins);
                        if (curr) {
                            printf("\nReloading plugin: %s\n", curr->name);
                            plugin_reload(&plugins, 0);
                        }
                    }
                    break;

                case 'w':
                case 'W':
                    /* Switch to oscillator plugin (slot 0) */
                    printf("\nSwitching to oscillator plugin\n");
                    plugin_select(&plugins, 0);
                    break;

                case 'e':
                case 'E':
                    /* Switch to fluidsynth plugin (slot 1) */
                    printf("\nSwitching to fluidsynth plugin\n");
                    plugin_select(&plugins, 1);
                    break;

                case '1':
                    /* Activate synth_basic mapping */
                    printf("\nActivating synth_basic mapping\n");
                    mapping_select(&mappings, &midi, &plugins, 0);
                    break;

                case '2':
                    /* Activate drums_basic mapping */
                    printf("\nActivating drums_basic mapping\n");
                    mapping_select(&mappings, &midi, &plugins, 1);
                    break;

                case '3':
                    /* Next mapping */
                    printf("\nSwitching to next mapping\n");
                    mapping_next(&mappings, &midi, &plugins);
                    break;

                case '4':
                    /* Previous mapping */
                    printf("\nSwitching to previous mapping\n");
                    mapping_prev(&mappings, &midi, &plugins);
                    break;
            }
        }

        /* Process MIDI events */
        midi_process(&midi);

        /* Generate audio */
        audio_graph_process(&graph, output_buffer);

        /* Write audio output */
        audio_write(&audio, output_buffer, BUFFER_FRAMES);
    }

    printf("\nShutting down...\n");

    /* Cleanup subsystems */
    mapping_cleanup(&mappings);
    audio_graph_cleanup(&graph);
    plugin_cleanup(&plugins);
    midi_cleanup(&midi);
    audio_cleanup(&audio);

    return 0;
}
