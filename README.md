it's a DAW that's being built that specifically maps onto My MPK Mini
technical specs are largely below, and the references of aseqdump outputs that made the root of this project are typed up in `midimap-mpk.txt`

---

# MIDI DAW - Modular Digital Audio Workstation

A modular, plugin-based MIDI synthesizer DAW written in C with ALSA backend.

## Features

- **Modular Plugin Architecture**: Load/unload plugins at runtime via `dlopen()`
- **Mapping Preset System**: Hot-swappable MIDI CC/PC mapping presets (also `dlopen()`)
- **ALSA Audio Backend**: Low-latency PCM output at 48kHz stereo
- **ALSA Sequencer MIDI Input**: Subscribe directly to MIDI devices
- **DSP Effects**: Built-in Schroeder reverb and pitch modulation
- **Hot-Swapping**: Switch plugins and mappings without restarting
- **SoundFont Support**: FluidSynth plugin for SF2 playback (default: FluidR3_GM)
- **MPK Mini Support**: Pre-configured for client 20 (keyboard/drums)

## Project Structure

```
midi-daw/
├── src/                    # Core framework
│   ├── daw.h               # Consolidated header (all types and prototypes)
│   ├── audio.c              # ALSA PCM backend + Schroeder reverb + pitch mod
│   ├── midi_input.c         # ALSA sequencer input with dispatch tables
│   ├── modules.c            # Plugin loader + mapping preset loader
│   └── main.c               # Main loop and keyboard control
├── include/plugin_api.h     # Plugin and mapping ABI/interface
├── plugins/                 # Runtime-loadable plugins
│   ├── oscillator/          # Polyphonic sine wave (16 voices)
│   └── fluidsynth/          # FluidSynth SoundFont playback
├── mappings/                # Runtime-loadable mapping presets
│   ├── synth_basic.c        # Synth CC/PC mapping (mod wheel, reverb)
│   └── drums_basic.c        # Drums CC/PC mapping (volume, pan, reverb)
├── config/soundfonts.yml    # SoundFont configuration
└── midimap-mpk.txt          # MPK Mini MIDI reference
```

## Building

```bash
make
```

This builds:
- `daw-bin` (main executable)
- `plugins/oscillator/oscillator.so`
- `plugins/fluidsynth/fluidsynth.so`
- `mappings/synth_basic.so`
- `mappings/drums_basic.so`

## Running

```bash
# Set plugin directory (optional, defaults to ./plugins)
export MIDI_DAW_PLUGIN_DIR=./plugins

# Set mapping directory (optional, defaults to ./mappings)
export MIDI_DAW_MAPPING_DIR=./mappings

# Run the DAW
./daw-bin
```

## Keyboard Controls

| Key | Action |
|-----|--------|
| W | Switch to oscillator plugin |
| E | Switch to fluidsynth plugin |
| R | Reload current plugin (hot-swap) |
| 1 | Activate synth_basic mapping |
| 2 | Activate drums_basic mapping |
| 3 | Switch to next mapping |
| 4 | Switch to previous mapping |
| Q / Ctrl+C | Quit |

## MIDI Configuration

Default setup for MPK Mini (client 20, port 0):
- Channel 0: Main keyboard (notes 48-72)
- Channel 9: Drum pads (notes 36-43)
- CC 1: Mod wheel / pitch modulation
- CC 70-77: Parameter knobs
- Program Change: Plugin switching via mapping presets

## DSP Effects

The audio graph includes built-in processing after the plugin output:

- **Schroeder Reverb**: 4 comb filters + 2 all-pass filters. Controlled via CC 70 in synth_basic mapping or CC 91 in drums_basic mapping.
- **Pitch Modulation**: Resampling-based pitch shift up to +/-1 semitone. Controlled via CC 1 (mod wheel) in synth_basic mapping. The mod wheel value is also forwarded to the active plugin for synth-side pitch modulation.

## Mapping Presets

Mapping presets are shared libraries that register MIDI event handlers (CC, Program Change) with the dispatch system. They can be hot-swapped at runtime.

Each mapping must implement:
- `mapping_get_name()` - Return human-readable name
- `mapping_get_api_version()` - Return `MAPPING_API_VERSION`
- `mapping_apply(midi, plugins)` - Register handlers
- `mapping_unapply(midi)` - Unregister handlers

**synth_basic**: CC 1 -> pitch mod + reverb, CC 70 -> reverb level, other CCs pass through, PC -> plugin select

**drums_basic**: All CCs pass through to plugin, PC -> plugin select

## Plugin Development

See `agents.md` for coding style guidelines.

Plugin API (from `include/plugin_api.h`):

```c
#include "plugin_api.h"

static int myplugin_init(plugin_instance_t *plugin) { ... }
static void myplugin_cleanup(plugin_instance_t *plugin) { ... }
static void myplugin_process(plugin_instance_t *plugin, float *output, int frames) { ... }
static void myplugin_handle_note(plugin_instance_t *plugin, int channel, int note, int velocity) { ... }
static void myplugin_handle_cc(plugin_instance_t *plugin, int channel, int cc, int value) { ... }
static void myplugin_handle_pitch_mod(plugin_instance_t *plugin, float semitones) { ... }

static plugin_instance_t my_plugin = {
    .name = "myplugin",
    .vtable = {
        .init = myplugin_init,
        .cleanup = myplugin_cleanup,
        .process = myplugin_process,
        .handle_note = myplugin_handle_note,
        .handle_cc = myplugin_handle_cc,
        .handle_pitch_mod = myplugin_handle_pitch_mod,
    }
};

PLUGIN_EXPORT(my_plugin)
```

Compile plugins:
```bash
gcc -fPIC -shared -Iinclude/ -omyplugin.so myplugin.c -lm
```

Compile mapping presets:
```bash
gcc -fPIC -shared -Iinclude/ -Isrc -omymapping.so mymapping.c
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
