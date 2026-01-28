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

    /* Register MIDI handlers */
    midi_register_handler(&midi, SND_SEQ_EVENT_NOTEON, handle_note_on, &plugins);
    midi_register_handler(&midi, SND_SEQ_EVENT_NOTEOFF, handle_note_off, &plugins);
    midi_register_handler(&midi, SND_SEQ_EVENT_CONTROLLER, handle_controller, &plugins);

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

    printf("\nMIDI DAW running. Press W for oscillator, E for fluidsynth. R to reload, Q to quit.\n\n");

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
    audio_graph_cleanup(&graph);
    plugin_cleanup(&plugins);
    midi_cleanup(&midi);
    audio_cleanup(&audio);

    return 0;
}
