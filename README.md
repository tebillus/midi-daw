# MIDI DAW - Modular Digital Audio Workstation

A modular, plugin-based MIDI synthesizer DAW written in C with ALSA backend.

## Features

- **Modular Plugin Architecture**: Load/unload plugins at runtime via `dlopen()`
- **ALSA Audio Backend**: Low-latency PCM output at 48kHz stereo
- **ALSA Sequencer MIDI Input**: Subscribe directly to MIDI devices
- **Hot-Swapping**: Switch plugins without restarting (W/E keys)
- **SoundFont Support**: FluidSynth plugin for SF2 playback (default: FluidR3_GM)
- **MPK88 Support**: Pre-configured for client 20 (MPK88 keyboard/drums)

## Project Structure

```
midi-daw/
├── src/                       # Core framework
│   ├── audio_backend.{h,c}    # ALSA PCM wrapper
│   ├── midi_input.{h,c}       # ALSA sequencer input
│   ├── plugin_system.{h,c}    # Dynamic plugin loader
│   ├── audio_graph.{h,c}      # Plugin audio pipeline
│   └── main.c                  # Main loop and keyboard control
├── include/plugin_api.h        # Plugin ABI/interface
├── plugins/                    # Runtime-loadable plugins
│   ├── oscillator/oscillator.c # Simple sine wave
│   └── fluidsynth/fluidsynth.c # FluidSynth SoundFont playback
├── config/soundfonts.yml       # SoundFont configuration
└── agents.md                   # Code style guidelines
```

## Building

```bash
make
```

This builds the main `daw-bin` executable and two example plugins:
- `plugins/oscillator/oscillator.so`
- `plugins/fluidsynth/fluidsynth.so`

## Running

```bash
# Set plugin directory (optional, defaults to ./plugins)
export MIDI_DAW_PLUGIN_DIR=/home/tebillus/programs/midi-daw/plugins

# Run the DAW
./daw-bin
```

## Keyboard Controls

- **W**: Switch to oscillator plugin
- **E**: Switch to fluidsynth plugin
- **R**: Reload current plugin (hot-swap)
- **Q** or **Ctrl+C**: Quit

## MIDI Configuration

Default setup for MPK88:
- Client 20, Port 0
- Channel 0: Main keyboard
- Channel 9: Drum pads
- CC 1: Modulation
- CC 70-77: Parameter knobs

## Plugin Development

See `agents.md` for coding style guidelines.

Basic plugin template:

```c
#include "plugin_api.h"

static int myplugin_init(plugin_instance_t *plugin) { ... }
static void myplugin_cleanup(plugin_instance_t *plugin) { ... }
static void myplugin_process(plugin_instance_t *plugin, float *output, int frames) { ... }

static plugin_instance_t my_plugin = {
    .name = "myplugin",
    .vtable = {
        .init = myplugin_init,
        .cleanup = myplugin_cleanup,
        .process = myplugin_process,
    }
};

PLUGIN_EXPORT(my_plugin)
```

Compile with:
```bash
gcc -fPIC -shared -Iinclude/ -omyplugin.so myplugin.c -lm
```

## SoundFonts

Default SoundFont: FluidR3_GM from `/usr/share/soundfonts/FluidR3_GM.sf2`

Add more SoundFonts in `config/soundfonts.yml`.

## Dependencies

- alsa-lib (development)
- alsa-plugins
- fluidsynth (development)
- gcc, make

## License

See project source files for individual licenses. Plugin API is LGPL-compatible.

## Next Steps

- Add more plugin types (filters, FX, sequencer)
- Implement sample playback plugin
- Add preset save/load (YAML/JSON)
- Implement LFO and envelope generators
- Add polyphonic voice management
