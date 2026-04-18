# Makefile for MIDI DAW
# Build rules for core framework, plugins, and mapping presets

CC = gcc
CFLAGS = -g -Wall -std=c99 -O2 -I$(INCLUDE_DIR) -D_GNU_SOURCE
LDFLAGS = -lasound -ldl -lm -lfluidsynth -rdynamic
PLUGIN_CFLAGS = -fPIC -shared

# Directory structure
SRC_DIR = src
INCLUDE_DIR = include
PLUGIN_DIR = plugins
MAPPING_DIR = mappings
BUILD_DIR = build

# Source files
CORE_SOURCES = $(SRC_DIR)/modules.c \
               $(SRC_DIR)/audio.c \
               $(SRC_DIR)/midi_input.c \
               $(SRC_DIR)/main.c

CORE_OBJECTS = $(BUILD_DIR)/modules.o \
               $(BUILD_DIR)/audio.o \
               $(BUILD_DIR)/midi_input.o \
               $(BUILD_DIR)/main.o

# Plugin source files
OSCILLATOR_PLUGIN = $(PLUGIN_DIR)/oscillator/oscillator.so
FLUIDSYNTH_PLUGIN = $(PLUGIN_DIR)/fluidsynth/fluidsynth.so

# Mapping preset files
SYNTH_MAPPING = $(MAPPING_DIR)/synth_basic.so
DRUMS_MAPPING = $(MAPPING_DIR)/drums_basic.so

# All targets
.PHONY: all clean plugins mappings

all: $(BUILD_DIR) daw-bin plugins mappings

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Main executable
daw-bin: $(CORE_OBJECTS)
	$(CC) -o $@ $(CORE_OBJECTS) $(LDFLAGS)

# Core object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Plugins
plugins: $(OSCILLATOR_PLUGIN) $(FLUIDSYNTH_PLUGIN)

$(OSCILLATOR_PLUGIN): $(PLUGIN_DIR)/oscillator/oscillator.c
	$(CC) $(CFLAGS) $(PLUGIN_CFLAGS) -I$(INCLUDE_DIR) -o $@ $< -lm

$(FLUIDSYNTH_PLUGIN): $(PLUGIN_DIR)/fluidsynth/fluidsynth.c
	$(CC) $(CFLAGS) $(PLUGIN_CFLAGS) -I$(INCLUDE_DIR) -o $@ $< -lfluidsynth

# Mapping presets
mappings: $(SYNTH_MAPPING) $(DRUMS_MAPPING)

$(SYNTH_MAPPING): $(MAPPING_DIR)/synth_basic.c
	$(CC) $(CFLAGS) $(PLUGIN_CFLAGS) -I$(INCLUDE_DIR) -Isrc -o $@ $<

$(DRUMS_MAPPING): $(MAPPING_DIR)/drums_basic.c
	$(CC) $(CFLAGS) $(PLUGIN_CFLAGS) -I$(INCLUDE_DIR) -Isrc -o $@ $<

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR) daw-bin $(OSCILLATOR_PLUGIN) $(FLUIDSYNTH_PLUGIN) $(SYNTH_MAPPING) $(DRUMS_MAPPING)

.PHONY: all clean plugins mappings