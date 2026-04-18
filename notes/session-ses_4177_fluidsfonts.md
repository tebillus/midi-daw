# Audio handling in code: soundfonts, mapping, and playback details

**Session ID:** ses_4177af9a4ffeyu4Y7gHSPxjR2J
**Created:** 1/22/2026, 8:43:10 PM
**Updated:** 1/22/2026, 9:02:56 PM

---

## User

look exclusively at the code here; how does this program handle audio? the mapping of and what not, soundfonts, etc.

---

## Assistant (Plan · minimax-m2.1-free · 7.8s)

I'll analyze the codebase to understand how it handles audio, soundfonts, and mappings. Let me start by exploring the repository structure and finding the relevant audio handling code.

```
Tool: bash

**Input:**
```json
{
  "command": "find /home/tebillus/repos/fluidsynth -type f -name \"*.c\" -o -name \"*.h\" -o -name \"*.cpp\" -o -name \"*.hpp\" | head -50",
  "description": "Find source files in the repository"
}
```
**Output:**
```
/home/tebillus/repos/fluidsynth/src/fluidsynth.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_iir_filter_impl.cpp
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_mixer.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_adsr_env.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rev.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rev.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_dsp_tables.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_mixer.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_iir_filter.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_event.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_chorus.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_dsp.cpp
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_iir_filter.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_chorus.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_lfo.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_adsr_env.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_phase.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_lfo.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_event.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice.h
/home/tebillus/repos/fluidsynth/src/fluid_wasapi_device_enumerate.c
/home/tebillus/repos/fluidsynth/src/bindings/fluid_filerenderer.c
/home/tebillus/repos/fluidsynth/src/bindings/fluid_rtkit.h
/home/tebillus/repos/fluidsynth/src/bindings/fluid_ladspa.h
/home/tebillus/repos/fluidsynth/src/bindings/fluid_cmd.h
/home/tebillus/repos/fluidsynth/src/bindings/fluid_rtkit.c
/home/tebillus/repos/fluidsynth/src/bindings/fluid_cmd.c
/home/tebillus/repos/fluidsynth/src/bindings/fluid_ladspa.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_coremidi.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_mdriver.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_midishare.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_adriver.h
/home/tebillus/repos/fluidsynth/src/drivers/fluid_jack.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_sdl3.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_adriver.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_wasapi.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_coreaudio_avaudiosession.h
/home/tebillus/repos/fluidsynth/src/drivers/fluid_mdriver.h
/home/tebillus/repos/fluidsynth/src/drivers/fluid_pipewire.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_sndmgr.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_oss.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_opensles.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_kai.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_alsa.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_dart.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_waveout.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_dsound.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_pulse.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_winmidi.c

```
```

```
Tool: bash

**Input:**
```json
{
  "command": "ls -la /home/tebillus/repos/fluidsynth",
  "description": "List repository root contents"
}
```
**Output:**
```
total 300
drwxr-xr-x 15 tebillus tebillus  4096 Jan 17 14:52 .
drwxr-xr-x 56 tebillus tebillus 12288 Jan 18 11:36 ..
-rw-r--r--  1 tebillus tebillus  5749 Jan 17 14:52 AUTHORS
drwxr-xr-x  2 tebillus tebillus  4096 Jan 17 14:52 .azure
-rw-r--r--  1 tebillus tebillus 72929 Jan 17 14:52 ChangeLog.old
-rw-r--r--  1 tebillus tebillus   667 Jan 17 14:52 .cirrus.yml
-rw-r--r--  1 tebillus tebillus  1653 Jan 17 14:52 .clang-format
-rw-r--r--  1 tebillus tebillus  2732 Jan 17 14:52 .clang-tidy
drwxr-xr-x  2 tebillus tebillus  4096 Jan 17 14:52 cmake_admin
-rw-r--r--  1 tebillus tebillus 38858 Jan 17 14:52 CMakeLists.txt
drwxr-xr-x  3 tebillus tebillus  4096 Jan 17 14:52 contrib
-rw-r--r--  1 tebillus tebillus  3265 Jan 17 14:52 CONTRIBUTING.md
drwxr-xr-x  8 tebillus tebillus  4096 Jan 17 14:52 doc
-rw-r--r--  1 tebillus tebillus  7098 Jan 17 14:52 FluidSynthConfig.cmake.in
-rw-r--r--  1 tebillus tebillus   226 Jan 17 14:52 fluidsynth.conf.in
-rw-r--r--  1 tebillus tebillus   326 Jan 17 14:52 fluidsynth.pc.in
-rw-r--r--  1 tebillus tebillus  1125 Jan 17 14:52 fluidsynth.service.in
-rw-r--r--  1 tebillus tebillus    38 Jan 17 14:52 fluidsynth.tmpfiles.in
drwxr-xr-x  2 tebillus tebillus  4096 Jan 17 14:52 gcem
drwxr-xr-x  7 tebillus tebillus  4096 Jan 22 20:42 .git
drwxr-xr-x  4 tebillus tebillus  4096 Jan 17 14:52 .github
-rw-r--r--  1 tebillus tebillus   371 Jan 17 14:52 .gitignore
-rw-r--r--  1 tebillus tebillus   170 Jan 17 14:52 .gitmodules
drwxr-xr-x  3 tebillus tebillus  4096 Jan 17 14:52 include
-rw-r--r--  1 tebillus tebillus 26419 Jan 17 14:52 LICENSE
drwxr-xr-x  2 tebillus tebillus  4096 Jan 17 14:52 .obs
-rw-r--r--  1 tebillus tebillus 13188 Jan 17 14:52 README.cmake.md
-rw-r--r--  1 tebillus tebillus  7214 Jan 17 14:52 README.md
drwxr-xr-x  2 tebillus tebillus  4096 Jan 17 14:52 sf2
-rw-r--r--  1 tebillus tebillus   416 Jan 17 14:52 sonar-project.properties
drwxr-xr-x 10 tebillus tebillus  4096 Jan 17 14:52 src
drwxr-xr-x  4 tebillus tebillus  4096 Jan 17 14:52 test
drwxr-xr-x  5 tebillus tebillus  4096 Jan 17 14:52 test-android
-rw-r--r--  1 tebillus tebillus  1599 Jan 17 14:52 THANKS
-rw-r--r--  1 tebillus tebillus  1319 Jan 17 14:52 TODO

```
```

---

## Assistant (Plan · minimax-m2.1-free · 167.4s)

This is FluidSynth, a SoundFont synthesizer. Let me explore the key audio handling components.

```
Tool: task

**Input:**
```json
{
  "command": "Explore the FluidSynth codebase structure",
  "description": "Explore audio and soundfont handling",
  "prompt": "Explore the FluidSynth codebase to understand how it handles audio, focusing on:\n\n1. Main audio synthesis engine (look at src/fluidsynth.c and related files)\n2. SoundFont loading and management (look for sfloader, sfont files)\n3. Voice rendering and mixing (look at rvoice directory)\n4. Audio driver system (look at drivers directory)\n5. How notes are mapped to samples (instrument mapping)\n\nProvide a summary of:\n- The overall architecture for audio processing\n- How SoundFonts are loaded and parsed\n- How the synthesis pipeline works from MIDI input to audio output\n- Key data structures for instrument/sample mapping\n- Any configuration mechanisms for audio settings\n\nReturn a detailed analysis with file paths and line numbers for key components.",
  "subagent_type": "explore"
}
```
**Output:**
```
Now I have all the information needed to provide a comprehensive analysis. Let me compile the detailed summary:

---

# FluidSynth Audio Processing Architecture Analysis

## 1. OVERALL ARCHITECTURE

FluidSynth follows a modular pipeline architecture for audio synthesis. Here's the overall flow:

```
MIDI Input → MIDI Router → Synthesizer → Mixer → Effects → Audio Driver → Output
```

### Key Entry Point
- **Main entry**: `/home/tebillus/repos/fluidsynth/src/fluidsynth.c` (line 356-1188)
  - Initializes settings, creates synth, loads SoundFonts, sets up MIDI router, creates audio driver

### Core Initialization (`fluid_synth_settings()` at `/home/tebillus/repos/fluidsynth/src/synth/fluid_synth.c:208-272`)
```c
void fluid_synth_settings(fluid_settings_t *settings)
{
    // Registers key synthesis settings:
    // - synth.polyphony (default 256)
    // - synth.midi-channels (default 16)
    // - synth.audio-channels, synth.audio-groups
    // - synth.sample-rate (default 44100)
    // - synth.gain (default 0.2)
    // - synth.reverb.*, synth.chorus.*
}
```

---

## 2. SOUNDFONT LOADING AND MANAGEMENT

### SoundFont Loader Structure
**File**: `/home/tebillus/repos/fluidsynth/src/sfloader/fluid_sfont.c`

SoundFont loading uses a plugin architecture with the base loader at lines 95-122:

```c
fluid_sfloader_t *new_fluid_sfloader(fluid_sfloader_load_t load, 
                                      fluid_sfloader_free_t free)
```

### SF2 File Parsing
**File**: `/home/tebillus/repos/fluidsynth/src/sfloader/fluid_sffile.c`

**Main parsing function**: `load_header()` at lines 561-639

The RIFF/SoundFont structure:
```
RIFF chunk (SFBK)
├── INFO chunk (metadata: name, version, etc.)
│   ├── IFIL (version) - line 694
│   ├── ISNG (engine) - line 796
│   ├── INAM (name) - line 797
│   └── ICMT (comment) - line 818
├── SDTA chunk (sample data)
│   ├── SMPL (16-bit samples) - line 901
│   └── SM24 (24-bit extension) - line 934
└── PDTA chunk (preset/instrument definitions) - line 629
    ├── PHDR (preset headers) - line 1007
    ├── PBAG (preset zones) - line 1012
    ├── PMOD (preset modulators) - line 1022
    ├── PGEN (preset generators) - line 1032
    ├── IHDR (instrument headers) - line 1047
    ├── IBAG (instrument zones) - line 1052
    ├── IMOD (instrument modulators) - line 1062
    ├── IGEN (instrument generators) - line 1072
    └── SHDR (sample headers) - line 1082
```

**Key structures** (from `/home/tebillus/repos/fluidsynth/src/sfloader/fluid_sffile.h`):
```c
typedef struct _SFData {
    fluid_rec_mutex_t mtx;
    fluid_list_t *preset;     // Sorted list of SFPreset
    fluid_list_t *inst;       // List of SFInst
    fluid_list_t *sample;     // List of fluid_sample_t
    fluid_list_t *info;       // Metadata
    uint32_t filesize;
    // ... version info, position tracking
} SFData;
```

### Default SoundFont Loader
**File**: `/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.c`

**Main loader function**: `fluid_defsfloader_load()` at lines 78-113

The loader creates a `fluid_defsfont_t` structure (lines 107-127 in defsfont.h):

```c
struct _fluid_defsfont_t {
    fluid_file_callbacks_t fcbs;
    char *filename;
    short *sampledata;        // Sample data in RAM
    char *sample24data;       // 24-bit LSB data
    fluid_list_t *sample;     // All samples
    fluid_list_t *preset;     // All presets
    fluid_list_t *inst;       // All instruments
    int mlock;                // Memory locking setting
    int dynamic_samples;      // Dynamic sample loading mode
};
```

### Dynamic Sample Loading
When `synth.dynamic-sample-loading` is enabled, samples are loaded on-demand:
- **File**: `/home/tebillus/repos/fluidsynth/src/sfloader/fluid_samplecache.c`
- Samples can be pinned/unpinned from memory based on usage

---

## 3. INSTRUMENT/SAMPLE MAPPING (NOTE-TO-SAMPLE)

### Zone Hierarchy
The mapping follows this hierarchy:
```
SoundFont
├── Presets (by bank/program)
│   ├── Preset Global Zone (applies to all preset zones)
│   ├── Preset Zones (key/velocity splits)
│   │   └── Instruments
│   │       ├── Instrument Global Zone
│   │       └── Instrument Zones (key/velocity splits)
│   │           └── Sample
```

### Key Data Structures
**File**: `/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.h`

**Zone range** (lines 63-70):
```c
struct _fluid_zone_range_t {
    int keylo, keyhi;    // Key range (0-127)
    int vello, velhi;    // Velocity range (0-127)
    unsigned char ignore; // For legato playing
};
```

**Preset zone** (lines 174-183):
```c
struct _fluid_preset_zone_t {
    fluid_preset_zone_t *next;
    char *name;
    fluid_inst_t *inst;           // Reference to instrument
    fluid_list_t *voice_zone;     // Instrument zones for voices
    fluid_zone_range_t range;     // Key/velocity range
    fluid_gen_t gen[GEN_LAST];    // Generators (SF2.01 section 8.1.3)
    fluid_mod_t *mod;             // Modulators
};
```

**Instrument zone** (lines 213-221):
```c
struct _fluid_inst_zone_t {
    fluid_inst_zone_t *next;
    char *name;
    fluid_sample_t *sample;        // The sample to play
    fluid_zone_range_t range;      // Key/velocity range
    fluid_gen_t gen[GEN_LAST];     // Generators (envelopes, tuning, etc.)
    fluid_mod_t *mod;              // Modulators
};
```

### Note Mapping Algorithm
**File**: `/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.c`

**Preset noteon function**: `fluid_defpreset_noteon()` at lines 186-189 calls internal function at lines 500+

The mapping process:
1. Get preset from bank/program (via `fluid_sfont_get_preset()`)
2. For each preset zone:
   - Check if key/velocity matches zone range (`fluid_zone_inside_range()`)
   - Get the instrument from the zone
3. For each instrument zone:
   - Check if key/velocity matches zone range
   - Create a voice with the sample

### Generator Types (from `/home/tebillus/repos/fluidsynth/src/synth/fluid_gen.c:29-95`)
```c
// 58 generators defined in SF2.01 spec:
// GEN_STARTADDROFS (0) - sample start offset
// GEN_ENDADDROFS (1) - sample end offset  
// GEN_STARTLOOPADDROFS (2) - loop start offset
// GEN_ENDLOOPADDROFS (3) - loop end offset
// GEN_MODLFOTOPITCH (5) - LFO to pitch
// GEN_FILTERFC (8) - filter cutoff
// GEN_PAN (17) - panning
// GEN_VOLENVDELAY (33) - volume envelope delay
// GEN_VOLENVATTACK (34) - volume envelope attack
// GEN_VOLENVDECAY (36) - volume envelope decay
// GEN_VOLENVSUSTAIN (37) - volume envelope sustain
// GEN_VOLENVRELEASE (38) - volume envelope release
// GEN_ATTENUATION (48) - attenuation (volume)
// GEN_COARSETUNE (51) - coarse tuning
// GEN_FINETUNE (52) - fine tuning
// GEN_SAMPLEID (56) - sample ID reference
// GEN_EXCLUSIVECLASS (57) - exclusive class (voice stealing)
// GEN_OVERRIDEROOTKEY (58) - root key override
// etc.
```

---

## 4. VOICE RENDERING AND MIXING

### Voice Architecture
**File**: `/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice.h`

**Main structures**:

**fluid_rvoice_t** (lines 160-167):
```c
struct _fluid_rvoice_t {
    fluid_rvoice_envlfo_t envlfo;   // Envelopes and LFOs
    fluid_rvoice_dsp_t dsp;         // DSP parameters
    fluid_iir_filter_t resonant_filter;      // Lowpass filter
    fluid_iir_filter_t resonant_custom_filter; // Custom filter
    fluid_rvoice_buffers_t buffers; // Output buffers (L,R,Reverb,Chorus)
};
```

**fluid_rvoice_dsp_t** (lines 86-131):
```c
struct _fluid_rvoice_dsp_t {
    enum fluid_interp interp_method;  // Interpolation method
    enum fluid_loop samplemode;       // Loop mode
    fluid_sample_t *sample;           // Sample to play
    
    int start, end;                   // Sample start/end
    int loopstart, loopend;           // Loop points
    
    fluid_real_t pitch;               // Pitch in midicents
    fluid_real_t root_pitch_hz;       // Root pitch in Hz
    fluid_real_t output_rate;         // Output sample rate
    
    fluid_real_t attenuation;         // Volume attenuation (dB)
    fluid_real_t min_attenuation_cB;  // Minimum attenuation estimate
    fluid_real_t synth_gain;          // Master gain
    
    fluid_phase_t phase;              // Current playback position
    fluid_real_t phase_incr;          // Samples to advance per step
};
```

### Voice Rendering Pipeline
**File**: `/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice.c`

**Main write function**: `fluid_rvoice_write()` at lines 302-488

Processing order (per block of FLUID_BUFSIZE=64 samples):
1. **Sample sanity check** (line 309-319)
   - Validates start/end/loop points
   
2. **Note-off check** (line 321-327)
   - Triggers release phase if needed
   
3. **Volume envelope** (line 331-339)
   - ADSR: Delay → Attack → Decay → Sustain → Release
   
4. **Modulation envelope** (line 341-344)
   - ADSR for filter/pitch modulation
   
5. **LFOs** (line 346-351)
   - Modulation LFO (vibrato, filter modulation)
   - Vibrato LFO
   
6. **Amplitude calculation** (line 353-358)
   - Applies attenuation, envelope, LFO modulation
   
7. **Phase calculation** (line 362-382)
   - Calculates pitch from key, tuning, LFOs, envelopes
   - Computes phase increment for sample rate conversion
   
8. **Portamento** (line 384-415)
   - Glide between notes if enabled
   
9. **Filter calculation** (line 438-458)
   - IIR filter coefficient calculation for cutoff/resonance
   
10. **Sample interpolation** (line 474)
    - Reads and interpolates sample data
    - Supports: NONE, LINEAR, 4THORDER, 7THORDER interpolation

11. **Filter application** (line 484)
    - Applies IIR filter to samples

### Mixer Architecture
**File**: `/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_mixer.c`

**Main mixer structure**: `fluid_rvoice_mixer_t` (lines 89-122)

```c
struct _fluid_rvoice_mixer_t {
    fluid_mixer_fx_t *fx;           // Effects units (reverb/chorus)
    fluid_mixer_buffers_t buffers;  // Audio buffers
    fluid_rvoice_eventhandler_t *eventhandler;
    
    fluid_rvoice_t **rvoices;       // Active voices array
    int polyphony;                  // Max voices
    int active_voices;              // Current voices
    
    int with_reverb, with_chorus;   // Effects enabled
};
```

**Mixing process** (lines 666-684 for single-threaded):
```c
static void fluid_render_loop_singlethread(fluid_rvoice_mixer_t *mixer, 
                                           int blockcount)
{
    // Zero buffers
    fluid_mixer_buffers_zero(buffers, current_blockcount);
    
    // For each active voice
    for(i = 0; i < mixer->active_voices; i++) {
        // Render voice to local buffer
        fluid_mixer_buffers_render_one(buffers, mixer->rvoices[i], ...);
    }
    
    // Apply effects
    fluid_rvoice_mixer_process_fx(mixer, current_blockcount);
}
```

### Effects Processing
**File**: `/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_mixer.c:130-266`

**Reverb**: Replaces or mixes into dry signal (lines 161-178)
```c
void fluid_rvoice_mixer_process_fx(fluid_rvoice_mixer_t *mixer, 
                                   int current_blockcount)
{
    // Reverb processes from fx_left_buf, outputs to reverb/chorus buffers
    reverb_process_func(mixer->fx[f].reverb, in, out_l, out_r);
    
    // Chorus processes similarly
    chorus_process_func(mixer->fx[f].chorus, in, out_l, out_r);
}
```

### Multi-threading Support
When `ENABLE_MIXER_THREADS` is enabled:
- Extra threads process voices in parallel (lines 1312-1570)
- Voices are distributed to worker threads
- Results are mixed back to main buffer
- Threshold: VOICES_PER_THREAD=8 (line 31)

---

## 5. AUDIO DRIVER SYSTEM

### Driver Architecture
**File**: `/home/tebillus/repos/fluidsynth/src/drivers/fluid_adriver.c`

**Driver definitions** (lines 28-37):
```c
struct _fluid_audriver_definition_t {
    const char *name;
    fluid_audio_driver_t *(*new)(fluid_settings_t *settings, 
                                 fluid_synth_t *synth);
    fluid_audio_driver_t *(*new2)(fluid_settings_t *settings,
                                   fluid_audio_func_t func,
                                   void *data);
    void (*free)(fluid_audio_driver_t *driver);
    void (*settings)(fluid_settings_t *settings);
};
```

**Available drivers** (lines 40-213):
- ALSA (alsa)
- JACK (jack) - Low-latency, network audio
- PulseAudio (pulseaudio)
- PipeWire (pipewire)
- OSS (oss)
- CoreAudio (coreaudio) - macOS
- DirectSound (dsound) - Windows
- WASAPI (wasapi) - Windows Vista+
- WaveOut (waveout) - Windows
- And others (PortAudio, SDL3, file output, etc.)

### Driver Initialization
**File**: `/home/tebillus/repos/fluidsynth/src/drivers/fluid_adriver.c:223-271`

```c
void fluid_audio_driver_settings(fluid_settings_t *settings)
{
    // Register settings
    fluid_settings_register_str(settings, "audio.sample-format", "16bits", 0);
    fluid_settings_register_int(settings, "audio.period-size", 64, 64, 8192, 0);
    fluid_settings_register_int(settings, "audio.periods", 16, 2, 64, 0);
    fluid_settings_register_int(settings, "audio.realtime-prio", ...);
    fluid_settings_register_str(settings, "audio.driver", "", 0);
    
    // Register available drivers
    for each driver {
        fluid_settings_add_option(settings, "audio.driver", driver->name);
        driver->settings(settings);
    }
}
```

**Main driver creation** (lines 338-369):
```c
fluid_audio_driver_t *new_fluid_audio_driver(fluid_settings_t *settings,
                                              fluid_synth_t *synth)
{
    const fluid_audriver_definition_t *def = find_fluid_audio_driver(settings);
    
    // Validate latency
    double srate; int period_size;
    fluid_settings_getnum(settings, "synth.sample-rate", &srate);
    fluid_settings_getint(settings, "audio.period-size", &period_size);
    
    // Create driver
    return (*def->new)(settings, synth);
}
```

### Driver Operation
Each driver implements a callback that:
1. Requests audio buffers from the audio API
2. Calls synthesis to fill buffers
3. Sends to audio output

**Example JACK driver** (`/home/tebillus/repos/fluidsynth/src/drivers/fluid_jack.c`):
- Creates JACK client
- Registers ports for each audio group
- Process callback fills buffers from synth

---

## 6. SYNTHESIS PIPELINE (MIDI INPUT TO AUDIO OUTPUT)

### MIDI Event Flow
**File**: `/home/tebillus/repos/fluidsynth/src/synth/fluid_synth.c`

**Note-on handling**:
```
fluid_synth_noteon() (line ~1800)
  → fluid_synth_noteon_LOCAL() (line ~2100)
    → fluid_synth_get_preset() (line ~3200) - Get preset by bank/program
      → preset->noteon() callback (e.g., fluid_defpreset_noteon)
        → fluid_synth_alloc_voice() (line ~4500)
          → fluid_voice_init() (in fluid_voice.c)
            → fluid_voice_start()
```

**Preset noteon** (`fluid_defsfont.c:186-189`):
```c
int fluid_defpreset_noteon(fluid_defpreset_t *defpreset, 
                           fluid_synth_t *synth,
                           int chan, int key, int vel)
{
    // For each preset zone
    for(zone = defpreset->zone; zone; zone = zone->next) {
        if(!fluid_zone_inside_range(&zone->range, key, vel))
            continue;
            
        fluid_inst_t *inst = fluid_preset_zone_get_inst(zone);
        
        // For each instrument zone
        for(izone = inst->zone; izone; izone = izone->next) {
            if(!fluid_zone_inside_range(&izone->range, key, vel))
                continue;
                
            fluid_sample_t *sample = fluid_inst_zone_get_sample(izone);
            
            // Allocate voice for this sample
            fluid_voice_t *voice = fluid_synth_alloc_voice(synth, sample, 
                                                            chan, key, vel,
                                                            &izone->range);
            if(voice != NULL) {
                // Copy generators from preset/instrument zones
                fluid_voice_start(voice);
            }
        }
    }
}
```

### Audio Rendering Loop
**File**: `/home/tebillus/repos/fluidsynth/src/synth/fluid_synth.c`

**Process function** (called by audio driver):
```c
int fluid_synth_process(fluid_synth_t *synth, int len, 
                        float **in, float **out)
{
    // Process pending events from queue
    fluid_synth_process_event_queue(synth);
    
    // Render audio blocks
    return fluid_synth_render_blocks(synth, len / FLUID_BUFSIZE);
}

static int fluid_synth_render_blocks(fluid_synth_t *synth, int blockcount)
{
    // For each block
    for(i = 0; i < blockcount; i++) {
        // Process mixer (render voices, apply effects)
        fluid_rvoice_mixer_render(mixer, FLUID_BUFSIZE);
        
        // Copy to output buffers
        left[i * FLUID_BUFSIZE + j] = mix_buffer_l[buf_offset + j];
        right[i * FLUID_BUFSIZE + j] = mix_buffer_r[buf_offset + j];
    }
}
```

### Modulation System
**File**: `/home/tebillus/repos/fluidsynth/src/synth/fluid_mod.c`

Modulators transform MIDI controllers into synthesis parameters:

```c
// Default modulators (fluid168-178_synth.c:)
fluid_mod_t default_vel2att_mod;      // Velocity → attenuation
fluid_mod_t default_vel2filter_mod;   // Velocity → filter cutoff
fluid_mod_t default_at2viblfo_mod;    // Aftertouch → vibrato LFO
fluid_mod_t default_pan_mod;          // CC10 → panning
fluid_mod_t default_expr_mod;         // CC11 → expression
fluid_mod_t default_reverb_mod;       // CC91 → reverb send
fluid_mod_t default_chorus_mod;       // CC93 → chorus send
fluid_mod_t default_pitch_bend_mod;   // Pitch wheel → pitch
```

---

## 7. KEY DATA STRUCTURES

### fluid_synth_t
**File**: `/home/tebillus/repos/fluidsynth/src/synth/fluid_synth.h`

```c
struct _fluid_synth_t {
    fluid_settings_t *settings;
    fluid_rvoice_eventhandler_t *eventhandler;
    fluid_list_t *sfont;           // Loaded SoundFonts
    
    fluid_channel_t **channel;     // MIDI channels (16-256)
    int midi_channels;
    
    fluid_voice_t **voice;         // Voices array
    int nvoice;                    // Polyphony
    int active_voice_count;
    
    int with_reverb, with_chorus;
    double gain;
    double sample_rate;
    
    // Tuning system
    fluid_private_t tuning_iter;
    // ... other fields
};
```

### fluid_voice_t
**File**: `/home/tebillus/repos/fluidsynth/src/synth/fluid_voice.h`

```c
struct _fluid_voice_t {
    int status;                    // FLUID_VOICE_ON, OFF, etc.
    int chan, key, vel;
    unsigned int id;               // Voice ID for tracking
    
    fluid_channel_t *channel;
    fluid_sample_t *sample;
    
    fluid_gen_t gen[GEN_LAST];     // Generators (nominal + mod + nrpn)
    fluid_mod_t mod[FLUID_VOICE_MOD]; // Modulators
    
    fluid_rvoice_t *rvoice;       // Real-time voice (DSP)
    fluid_rvoice_t *overflow_rvoice;
    
    // Runtime parameters
    fluid_real_t pan, balance;
    fluid_real_t attenuation;
    fluid_real_t pitch;
    fluid_real_t root_pitch;
};
```

---

## 8. CONFIGURATION MECHANISMS

### Settings System
**File**: `/home/tebillus/repos/fluidsynth/src/utils/fluid_settings.c`

**Key synthesis settings**:
```c
// Polyphony and timing
synth.polyphony (256)           // Max voices
synth.midi-channels (16)        // MIDI channels (must be multiple of 16)
synth.sample-rate (44100)       // Hz (8000-96000)
synth.min-note-length (10ms)    // Minimum note duration

// Audio output
synth.audio-channels (1)        // Stereo channel pairs
synth.audio-groups (1)          // Audio groups (for routing)
synth.effects-channels (2)      // Effects channels
synth.gain (0.2)                // Master gain (0-10)

// Reverb
synth.reverb.active (1)
synth.reverb.room-size (0.2)
synth.reverb.damp (0.0)
synth.reverb.width (0.5)
synth.reverb.level (0.9)

// Chorus
synth.chorus.active (1)
synth.chorus.nr (3)
synth.chorus.level (2.0)
synth.chorus.speed (0.3 Hz)
synth.chorus.depth (8 ms)

// Sample loading
synth.dynamic-sample-loading (0)  // Load samples on-demand
synth.lock-memory (1)              // Try to lock samples in RAM

// Interpolation
synth.interp-method (4)            // 0=NONE, 1=LINEAR, 4=4THORDER, 7=7THORDER
```

### Real-time Settings
Settings marked as "realtime" take effect immediately:
- `synth.gain` - Master volume
- `synth.polyphony` - Voice limit
- `synth.reverb.*` - Reverb parameters
- `synth.chorus.*` - Chorus parameters

---

## 9. KEY FILE LOCATIONS SUMMARY

| Component | File | Key Functions |
|-----------|------|--------------|
| Main entry | `src/fluidsynth.c` | `main()` (356), initialization |
| Synth core | `src/synth/fluid_synth.c` | `fluid_synth_noteon()`, `fluid_synth_process()` |
| Voice control | `src/synth/fluid_voice.c` | `fluid_voice_init()`, `fluid_voice_start()` |
| Generators | `src/synth/fluid_gen.c` | `fluid_gen_init()`, `fluid_voice_update_param()` |
| Modulators | `src/synth/fluid_mod.c` | Modulator processing |
| SoundFont loader | `src/sfloader/fluid_sffile.c` | `load_header()`, `process_pdta()` |
| Default loader | `src/sfloader/fluid_defsfont.c` | `fluid_defsloader_load()`, `fluid_defpreset_noteon()` |
| Voice DSP | `src/rvoice/fluid_rvoice.c` | `fluid_rvoice_write()` |
| Mixer | `src/rvoice/fluid_rvoice_mixer.c` | `fluid_render_loop_singlethread()` |
| Audio drivers | `src/drivers/fluid_adriver.c` | `new_fluid_audio_driver()` |
| Settings | `src/utils/fluid_settings.c` | `fluid_settings_register_*()` |

---

## 10. AUDIO FLOW DIAGRAM

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                           FLUIDSYNTH AUDIO PIPELINE                         │
└─────────────────────────────────────────────────────────────────────────────┘

 MIDI INPUT                      SYNTHESIS                       AUDIO OUTPUT
─────────────                    ──────────                       ────────────
                                
  MIDI Event              ┌────────────────────┐
  ────────────            │   fluid_synth_t    │
                         │                    │
  Note On ───────────────→│  Note Handler      │
  (chan, key, vel)        │                    │
                         │  ┌──────────────┐  │
                         │  │ MIDI Channels │  │ 16-256 channels
                         │  │ (fluid_chan)  │  │
                         │  └──────────────┘  │
                         │                    │
                         │  ┌──────────────┐  │
                         │  │    Voices    │  │ 256 max polyphony
                         │  │(fluid_voice) │  │
                         │  └──────────────┘  │
                         └─────────┬──────────┘
                                   │
                                   ▼
                         ┌────────────────────┐
                         │ fluid_rvoice_t     │  Per-voice DSP
                         │ (Real-time Voice)  │
                         │                    │
                         │  ┌──────────────┐  │
                         │  │  Envelopes   │  │  ADSR Vol + Mod Env
                         │  │     LFOs     │  │  Mod + Vib LFO
                         │  │    Filters   │  │  Lowpass IIR
                         │  │ Interpolation│  │  Sample rate conversion
                         │  └──────────────┘  │
                         └─────────┬──────────┘
                                   │
                                   ▼
                         ┌────────────────────┐
                         │ fluid_rvoice_mixer │  Voice mixing + effects
                         │                    │
                         │  ┌──────────────┐  │
                         │  │ Voice Render │  │  Process all active voices
                         │  │   (64 samp)  │  │
                         │  └──────────────┘  │
                         │                    │
                         │  ┌──────────────┐  │
                         │  │   Reverb     │  │  Model reverb
                         │  │   Chorus     │  │  Modulation effect
                         │  └──────────────┘  │
                         │                    │
                         └─────────┬──────────┘
                                   │
                                   ▼
                         ┌────────────────────┐
                         │  Audio Driver      │  Platform-specific
                         │                    │
                         │  ALSA / PulseAudio │  Linux
                         │  CoreAudio         │  macOS
                         │  WASAPI / WaveOut  │  Windows
                         │  JACK              │  Pro audio
                         │  PipeWire          │  Modern Linux
                         └────────────────────┘
```

---

This comprehensive analysis covers the major components of FluidSynth's audio processing architecture, including SoundFont loading, instrument/sample mapping, voice rendering, mixing, effects processing, and audio output.

<task_metadata>
session_id: ses_4177ab7cbffe0r1saFaN42ofgT
</task_metadata>
```
```

---

## Assistant (Plan · minimax-m2.1-free · 13.6s)

Based on my analysis of the FluidSynth codebase, here's how it handles audio:

## Audio Architecture Overview

**FluidSynth is a SoundFont 2 synthesizer** that follows this pipeline:

```
MIDI Input → Synthesizer → Mixer → Effects → Audio Driver → Output
```

## SoundFont Loading (`src/sfloader/`)

SoundFonts are loaded via a plugin architecture:

- **Main loader**: `fluid_defsfont.c:78-113` - parses SF2 files
- **File format** (`fluid_sffile.c:561-639`): RIFF/SFBK structure with:
  - **INFO chunk** - metadata (name, version, comments)
  - **SDTA chunk** - sample data (16-bit PCM, optional 24-bit extension)
  - **PDTA chunk** - preset/instrument definitions

## Note-to-Sample Mapping

The mapping hierarchy (`fluid_defsfont.h`):

```
SoundFont
├── Presets (by bank/program)
│   ├── Preset Global Zone
│   └── Preset Zones (key/velocity splits) → Instruments
│       └── Instrument Zones (key/velocity splits) → Samples
```

**Key structures**:
- `fluid_preset_zone_t` (`defsfont.h:174-183`) - maps key/vel ranges to instruments
- `fluid_inst_zone_t` (`defsfont.h:213-221`) - maps key/vel ranges to samples
- `fluid_zone_range_t` (`defsfont.h:63-70`) - defines key (0-127) and velocity ranges

**Mapping algorithm** (`fluid_defsfont.c:500+`):
1. Lookup preset by bank/program number
2. Find matching preset zones by key/velocity
3. Get instrument from each zone
4. Find matching instrument zones by key/velocity
5. Allocate voice for each matching sample

## Voice Rendering (`src/rvoice/fluid_rvoice.c`)

Each voice processes 64-sample blocks through:

1. **ADSR Envelope** - volume envelope (attack, decay, sustain, release)
2. **Modulation LFO** - vibrato/filter modulation
3. **Pitch calculation** - key + tuning + LFOs + envelopes
4. **Filter** - IIR lowpass filter with resonance
5. **Sample interpolation** - reads sample at calculated phase position
6. **Output** - mixes to left/right/reverb/chorus buffers

## Audio Drivers (`src/drivers/`)

Supports multiple backends:
- **Linux**: ALSA, PulseAudio, PipeWire, JACK, OSS
- **macOS**: CoreAudio
- **Windows**: WASAPI, WaveOut, DirectSound
- **Mobile**: OpenSLES, SDL3

## Key Settings

Major configurable parameters (`fluid_synth_settings()` at `src/synth/fluid_synth.c:208-272`):
- `synth.polyphony` (default 256) - max voices
- `synth.sample-rate` (default 44100)
- `synth.gain` - master volume
- `synth.reverb.*`, `synth.chorus.*` - effects parameters
- `synth.interp-method` - sample interpolation (0=NONE to 7=7th-order)

The synthesis is entirely sample-based - it plays back recorded samples from SoundFonts with pitch shifting, envelope shaping, and filtering applied in real-time.

---

## User

in fluid_defsfont.h:

typedef struct _fluid_defsfont_t fluid_defsfont_t;
typedef struct _fluid_defpreset_t fluid_defpreset_t;
typedef struct _fluid_preset_zone_t fluid_preset_zone_t;
typedef struct _fluid_inst_t fluid_inst_t;
typedef struct _fluid_inst_zone_t fluid_inst_zone_t;            /**< Soundfont Instrument Zone */
typedef struct _fluid_voice_zone_t fluid_voice_zone_t; 

where are these typedefs introduced? what do they consist of?

---

## Assistant (Plan · minimax-m2.1-free · 7.7s)

Let me search for where these struct definitions are actually introduced.

```
Tool: grep

**Input:**
```json
{
  "include": "*.h",
  "pattern": "struct _fluid_defsfont_t"
}
```
**Output:**
```
Found 2 matches
/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.h:
  Line 55: typedef struct _fluid_defsfont_t fluid_defsfont_t;
  Line 107: struct _fluid_defsfont_t
```
```

```
Tool: grep

**Input:**
```json
{
  "include": "*.h",
  "pattern": "struct _fluid_defpreset_t"
}
```
**Output:**
```
Found 2 matches
/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.h:
  Line 56: typedef struct _fluid_defpreset_t fluid_defpreset_t;
  Line 147: struct _fluid_defpreset_t
```
```

```
Tool: grep

**Input:**
```json
{
  "include": "*.h",
  "pattern": "struct _fluid_preset_zone_t"
}
```
**Output:**
```
Found 2 matches
/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.h:
  Line 57: typedef struct _fluid_preset_zone_t fluid_preset_zone_t;
  Line 174: struct _fluid_preset_zone_t
```
```

```
Tool: grep

**Input:**
```json
{
  "include": "*.h",
  "pattern": "struct _fluid_inst_t"
}
```
**Output:**
```
Found 2 matches
/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.h:
  Line 58: typedef struct _fluid_inst_t fluid_inst_t;
  Line 194: struct _fluid_inst_t
```
```

```
Tool: grep

**Input:**
```json
{
  "include": "*.h",
  "pattern": "struct _fluid_inst_zone_t"
}
```
**Output:**
```
Found 2 matches
/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.h:
  Line 59: typedef struct _fluid_inst_zone_t fluid_inst_zone_t;            /**< Soundfont Instrument Zone */
  Line 213: struct _fluid_inst_zone_t
```
```

```
Tool: grep

**Input:**
```json
{
  "include": "*.h",
  "pattern": "struct _fluid_voice_zone_t"
}
```
**Output:**
```
Found 2 matches
/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.h:
  Line 60: typedef struct _fluid_voice_zone_t fluid_voice_zone_t;
  Line 74: struct _fluid_voice_zone_t
```
```

---

## Assistant (Plan · minimax-m2.1-free · 4.1s)

All the struct definitions are in `fluid_defsfont.h`. Let me read the actual struct bodies:

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.h"
}
```
**Output:**
```
<file>
00001| /* FluidSynth - A Software Synthesizer
00002|  *
00003|  * Copyright (C) 2003  Peter Hanappe and others.
00004|  *
00005|  * SoundFont loading code borrowed from Smurf SoundFont Editor by Josh Green
00006|  *
00007|  * This library is free software; you can redistribute it and/or
00008|  * modify it under the terms of the GNU Lesser General Public License
00009|  * as published by the Free Software Foundation; either version 2.1 of
00010|  * the License, or (at your option) any later version.
00011|  *
00012|  * This library is distributed in the hope that it will be useful, but
00013|  * WITHOUT ANY WARRANTY; without even the implied warranty of
00014|  * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
00015|  * Lesser General Public License for more details.
00016|  *
00017|  * You should have received a copy of the GNU Lesser General Public
00018|  * License along with this library; if not, see
00019|  * <https://www.gnu.org/licenses/>.
00020|  */
00021| 
00022| 
00023| #ifndef _FLUID_DEFSFONT_H
00024| #define _FLUID_DEFSFONT_H
00025| 
00026| 
00027| #include "fluidsynth.h"
00028| #include "fluidsynth_priv.h"
00029| #include "fluid_sffile.h"
00030| #include "fluid_list.h"
00031| #include "fluid_mod.h"
00032| #include "fluid_gen.h"
00033| #include "fluid_sfont.h"
00034| 
00035| 
00036| 
00037| /*-----------------------------------sfont.h----------------------------*/
00038| 
00039| #define SF_SAMPMODES_LOOP	1
00040| #define SF_SAMPMODES_UNROLL	2
00041| 
00042| #define SF_MIN_SAMPLERATE	400
00043| #define SF_MAX_SAMPLERATE	50000
00044| 
00045| #define SF_MIN_SAMPLE_LENGTH	32
00046| 
00047| #ifdef __cplusplus
00048| extern "C" {
00049| #endif
00050| 
00051| /***************************************************************
00052|  *
00053|  *       FORWARD DECLARATIONS
00054|  */
00055| typedef struct _fluid_defsfont_t fluid_defsfont_t;
00056| typedef struct _fluid_defpreset_t fluid_defpreset_t;
00057| typedef struct _fluid_preset_zone_t fluid_preset_zone_t;
00058| typedef struct _fluid_inst_t fluid_inst_t;
00059| typedef struct _fluid_inst_zone_t fluid_inst_zone_t;            /**< Soundfont Instrument Zone */
00060| typedef struct _fluid_voice_zone_t fluid_voice_zone_t;
00061| 
00062| /* defines the velocity and key range for a zone */
00063| struct _fluid_zone_range_t
00064| {
00065|     int keylo;
00066|     int keyhi;
00067|     int vello;
00068|     int velhi;
00069|     unsigned char ignore;	/* set to TRUE for legato playing to ignore this range zone */
00070| };
00071| 
00072| /* Stored on a preset zone to keep track of the inst zones that could start a voice
00073|  * and their combined preset zone/instrument zone ranges */
00074| struct _fluid_voice_zone_t
00075| {
00076|     fluid_inst_zone_t *inst_zone;
00077|     fluid_zone_range_t range;
00078| };
00079| 
00080| /*
00081| 
00082|   Public interface
00083| 
00084|  */
00085| 
00086| fluid_sfont_t *fluid_defsfloader_load(fluid_sfloader_t *loader, const char *filename);
00087| 
00088| 
00089| int fluid_defsfont_sfont_delete(fluid_sfont_t *sfont);
00090| const char *fluid_defsfont_sfont_get_name(fluid_sfont_t *sfont);
00091| fluid_preset_t *fluid_defsfont_sfont_get_preset(fluid_sfont_t *sfont, int bank, int prenum);
00092| void fluid_defsfont_sfont_iteration_start(fluid_sfont_t *sfont);
00093| fluid_preset_t *fluid_defsfont_sfont_iteration_next(fluid_sfont_t *sfont);
00094| 
00095| 
00096| void fluid_defpreset_preset_delete(fluid_preset_t *preset);
00097| const char *fluid_defpreset_preset_get_name(fluid_preset_t *preset);
00098| int fluid_defpreset_preset_get_banknum(fluid_preset_t *preset);
00099| int fluid_defpreset_preset_get_num(fluid_preset_t *preset);
00100| int fluid_defpreset_preset_noteon(fluid_preset_t *preset, fluid_synth_t *synth, int chan, int key, int vel);
00101| 
00102| int fluid_zone_inside_range(fluid_zone_range_t *zone_range, int key, int vel);
00103| 
00104| /*
00105|  * fluid_defsfont_t
00106|  */
00107| struct _fluid_defsfont_t
00108| {
00109|     fluid_file_callbacks_t fcbs; /* the file callbacks used to load this Soundfont */
00110|     char *filename;           /* the filename of this soundfont */
00111|     unsigned int samplepos;   /* the position in the file at which the sample data starts */
00112|     unsigned int samplesize;  /* the size of the sample data in bytes */
00113|     short *sampledata;        /* the sample data, loaded in ram */
00114| 
00115|     unsigned int sample24pos;       /* position within sffd of the sm24 chunk, set to zero if no 24 bit sample support */
00116|     unsigned int sample24size;      /* length within sffd of the sm24 chunk */
00117|     char *sample24data;        /* if not NULL, the least significant byte of the 24bit sample data, loaded in ram */
00118| 
00119|     fluid_sfont_t *sfont;           /* pointer to parent sfont */
00120|     fluid_list_t *sample;           /* the samples in this soundfont */
00121|     fluid_list_t *preset;           /* the presets of this soundfont */
00122|     fluid_list_t *inst;             /* the instruments of this soundfont */
00123|     int mlock;                      /* Should we try memlock (avoid swapping)? */
00124|     int dynamic_samples;            /* Enables dynamic sample loading if set */
00125| 
00126|     fluid_list_t *preset_iter_cur;       /* the current preset in the iteration */
00127| };
00128| 
00129| 
00130| fluid_defsfont_t *new_fluid_defsfont(fluid_settings_t *settings);
00131| int delete_fluid_defsfont(fluid_defsfont_t *defsfont);
00132| int fluid_defsfont_load(fluid_defsfont_t *defsfont, const fluid_file_callbacks_t *file_callbacks, const char *file);
00133| const char *fluid_defsfont_get_name(fluid_defsfont_t *defsfont);
00134| fluid_preset_t *fluid_defsfont_get_preset(fluid_defsfont_t *defsfont, int bank, int prenum);
00135| void fluid_defsfont_iteration_start(fluid_defsfont_t *defsfont);
00136| fluid_preset_t *fluid_defsfont_iteration_next(fluid_defsfont_t *defsfont);
00137| int fluid_defsfont_load_sampledata(fluid_defsfont_t *defsfont, SFData *sfdata, fluid_sample_t *sample);
00138| int fluid_defsfont_load_all_sampledata(fluid_defsfont_t *defsfont, SFData *sfdata);
00139| 
00140| int fluid_defsfont_add_sample(fluid_defsfont_t *defsfont, fluid_sample_t *sample);
00141| int fluid_defsfont_add_preset(fluid_defsfont_t *defsfont, fluid_defpreset_t *defpreset);
00142| 
00143| 
00144| /*
00145|  * fluid_preset_t
00146|  */
00147| struct _fluid_defpreset_t
00148| {
00149|     fluid_defpreset_t *next;
00150|     char name[21];                        /* the name of the preset */
00151|     unsigned int bank;                    /* the bank number */
00152|     unsigned int num;                     /* the preset number */
00153|     fluid_preset_zone_t *global_zone;        /* the global zone of the preset */
00154|     fluid_preset_zone_t *zone;               /* the chained list of preset zones */
00155|     int pinned;                           /* preset samples pinned to sample cache? */
00156| };
00157| 
00158| fluid_defpreset_t *new_fluid_defpreset(void);
00159| void delete_fluid_defpreset(fluid_defpreset_t *defpreset);
00160| fluid_defpreset_t *fluid_defpreset_next(fluid_defpreset_t *defpreset);
00161| int fluid_defpreset_import_sfont(fluid_defpreset_t *defpreset, SFPreset *sfpreset, fluid_defsfont_t *defsfont, SFData *sfdata);
00162| int fluid_defpreset_set_global_zone(fluid_defpreset_t *defpreset, fluid_preset_zone_t *zone);
00163| int fluid_defpreset_add_zone(fluid_defpreset_t *defpreset, fluid_preset_zone_t *zone);
00164| fluid_preset_zone_t *fluid_defpreset_get_zone(fluid_defpreset_t *defpreset);
00165| fluid_preset_zone_t *fluid_defpreset_get_global_zone(fluid_defpreset_t *defpreset);
00166| int fluid_defpreset_get_banknum(fluid_defpreset_t *defpreset);
00167| int fluid_defpreset_get_num(fluid_defpreset_t *defpreset);
00168| const char *fluid_defpreset_get_name(fluid_defpreset_t *defpreset);
00169| int fluid_defpreset_noteon(fluid_defpreset_t *defpreset, fluid_synth_t *synth, int chan, int key, int vel);
00170| 
00171| /*
00172|  * fluid_preset_zone
00173|  */
00174| struct _fluid_preset_zone_t
00175| {
00176|     fluid_preset_zone_t *next;
00177|     char *name;
00178|     fluid_inst_t *inst;
00179|     fluid_list_t *voice_zone;
00180|     fluid_zone_range_t range;
00181|     fluid_gen_t gen[GEN_LAST];
00182|     fluid_mod_t *mod;  /* List of modulators */
00183| };
00184| 
00185| fluid_preset_zone_t *new_fluid_preset_zone(char *name);
00186| void delete_fluid_preset_zone(fluid_preset_zone_t *zone);
00187| fluid_preset_zone_t *fluid_preset_zone_next(fluid_preset_zone_t *zone);
00188| int fluid_preset_zone_import_sfont(fluid_preset_zone_t *zone, fluid_preset_zone_t *global_zone, SFZone *sfzone, fluid_defsfont_t *defssfont, SFData *sfdata);
00189| fluid_inst_t *fluid_preset_zone_get_inst(fluid_preset_zone_t *zone);
00190| 
00191| /*
00192|  * fluid_inst_t
00193|  */
00194| struct _fluid_inst_t
00195| {
00196|     char name[21];
00197|     int source_idx; /* Index of instrument in source Soundfont */
00198|     fluid_inst_zone_t *global_zone;
00199|     fluid_inst_zone_t *zone;
00200| };
00201| 
00202| fluid_inst_t *new_fluid_inst(void);
00203| fluid_inst_t *fluid_inst_import_sfont(int inst_idx, fluid_defsfont_t *defsfont, SFData *sfdata);
00204| void delete_fluid_inst(fluid_inst_t *inst);
00205| int fluid_inst_set_global_zone(fluid_inst_t *inst, fluid_inst_zone_t *zone);
00206| int fluid_inst_add_zone(fluid_inst_t *inst, fluid_inst_zone_t *zone);
00207| fluid_inst_zone_t *fluid_inst_get_zone(fluid_inst_t *inst);
00208| fluid_inst_zone_t *fluid_inst_get_global_zone(fluid_inst_t *inst);
00209| 
00210| /*
00211|  * fluid_inst_zone_t
00212|  */
00213| struct _fluid_inst_zone_t
00214| {
00215|     fluid_inst_zone_t *next;
00216|     char *name;
00217|     fluid_sample_t *sample;
00218|     fluid_zone_range_t range;
00219|     fluid_gen_t gen[GEN_LAST];
00220|     fluid_mod_t *mod;  /* List of modulators */
00221| };
00222| 
00223| 
00224| fluid_inst_zone_t *new_fluid_inst_zone(char *name);
00225| void delete_fluid_inst_zone(fluid_inst_zone_t *zone);
00226| fluid_inst_zone_t *fluid_inst_zone_next(fluid_inst_zone_t *zone);
00227| int fluid_inst_zone_import_sfont(fluid_inst_zone_t *inst_zone, fluid_inst_zone_t *global_inst_zone, SFZone *sfzone, fluid_defsfont_t *defsfont, SFData *sfdata);
00228| fluid_sample_t *fluid_inst_zone_get_sample(fluid_inst_zone_t *zone);
00229| 
00230| 
00231| int fluid_sample_import_sfont(fluid_sample_t *sample, SFSample *sfsample, fluid_defsfont_t *defsfont);
00232| int fluid_sample_in_rom(fluid_sample_t *sample);
00233| 
00234| #ifdef __cplusplus
00235| }
00236| #endif
00237| 
00238| #endif  /* _FLUID_SFONT_H */
00239| 

(End of file - total 239 lines)
</file>
```
```

---

## Assistant (Plan · minimax-m2.1-free · 14.3s)

All the typedefs are defined in `/home/tebillus/repos/fluidsynth/src/sfloader/fluid_defsfont.h`. Here's what each struct consists of:

## Struct Definitions

**`struct _fluid_defsfont_t`** (line 107-127) - The SoundFont container:
```c
- fluid_file_callbacks_t fcbs       // File I/O callbacks
- char *filename                    // SoundFont filename
- unsigned int samplepos/samplesize // Sample data location in file
- short *sampledata                 // Loaded sample data (RAM)
- char *sample24data                // 24-bit sample LSB data
- fluid_sfont_t *sfont              // Parent sfont pointer
- fluid_list_t *sample              // All samples list
- fluid_list_t *preset              // All presets list  
- fluid_list_t *inst                // All instruments list
- int mlock, dynamic_samples        // Memory/lazy-loading settings
```

**`struct _fluid_defpreset_t`** (line 147-156) - A preset (program):
```c
- fluid_defpreset_t *next           // Linked list
- char name[21]                     // Preset name
- unsigned int bank, num            // Bank/program numbers
- fluid_preset_zone_t *global_zone  // Global zone (applies to all zones)
- fluid_preset_zone_t *zone         // Linked list of preset zones
- int pinned                        // Cache pinning flag
```

**`struct _fluid_preset_zone_t`** (line 174-183) - Key/velocity split linking preset to instrument:
```c
- fluid_preset_zone_t *next         // Linked list
- char *name                        // Zone name
- fluid_inst_t *inst                // Associated instrument
- fluid_list_t *voice_zone          // Compiled voice zones
- fluid_zone_range_t range          // keylo, keyhi, vello, velhi
- fluid_gen_t gen[GEN_LAST]         // 58 SF2 generators
- fluid_mod_t *mod                  // Modulator list
```

**`struct _fluid_inst_t`** (line 194-200) - An instrument:
```c
- char name[21]                     // Instrument name
- int source_idx                    // Index in source SoundFont
- fluid_inst_zone_t *global_zone    // Global zone
- fluid_inst_zone_t *zone           // Linked list of zones
```

**`struct _fluid_inst_zone_t`** (line 213-221) - Key/velocity split linking instrument to sample:
```c
- fluid_inst_zone_t *next           // Linked list
- char *name                        // Zone name
- fluid_sample_t *sample            // Target sample
- fluid_zone_range_t range          // key/velocity ranges
- fluid_gen_t gen[GEN_LAST]         // Generators (envelopes, tuning, etc.)
- fluid_mod_t *mod                  // Modulator list
```

**`struct _fluid_voice_zone_t`** (line 74-78) - Cached voice mapping (runtime optimization):
```c
- fluid_inst_zone_t *inst_zone      // Instrument zone
- fluid_zone_range_t range          // Combined preset+inst zone range
```

## Zone Hierarchy

```
fluid_defsfont_t
├── fluid_list_t *preset → fluid_defpreset_t
│   └── global_zone → fluid_preset_zone_t
│   └── zone list → fluid_preset_zone_t
│       └── inst → fluid_inst_t
│           └── global_zone → fluid_inst_zone_t
│           └── zone list → fluid_inst_zone_t
│               └── sample → fluid_sample_t
└── fluid_list_t *sample → fluid_sample_t
```

---

