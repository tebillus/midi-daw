/* Plugin API - Standardized plugin interface for MIDI DAW
 *
 * This file defines the ABI that all plugins must implement to work
 * with the modular DAW system. Plugins are shared libraries (.so files)
 * that can be loaded and hot-swapped at runtime.
 *
 * Version 1.0
 */

#ifndef PLUGIN_API_H
#define PLUGIN_API_H

#include <stdint.h>

/* API version for compatibility checking */
#define PLUGIN_API_VERSION 1

/* Parameter types for plugin controls */
typedef enum {
    PARAM_TYPE_FLOAT = 0, /* Floating point parameter (0.0f - 1.0f) */
    PARAM_TYPE_INT = 1,   /* Integer parameter */
    PARAM_TYPE_BOOL = 2   /* Boolean parameter */
} param_type_t;

/* Parameter metadata for UI/routing */
typedef struct {
    char *name;           /* Display name */
    param_type_t type;    /* Data type */
    float min;            /* Minimum value */
    float max;            /* Maximum value */
    float default_val;    /* Default value */
} param_info_t;

/* Forward declaration for plugin instance */
struct plugin_instance;

/* Plugin virtual function table - all callbacks */
typedef struct {
    /* Lifecycle management */
    int (*init)(struct plugin_instance *plugin);

    /* Function: cleanup
     * Purpose: Release plugin resources
     * Parameters: plugin (plugin instance)
     */
    void (*cleanup)(struct plugin_instance *plugin);

    /* Function: process
     * Purpose: Generate audio samples
     * Parameters: plugin (instance to process), output (buffer), frames (samples)
     */
    void (*process)(struct plugin_instance *plugin, float *output, int frames);

    /* Optional parameter control */
    void (*set_param)(struct plugin_instance *plugin, int id, float value);
    float (*get_param)(struct plugin_instance *plugin, int id);

    /* Optional MIDI handling */
    void (*handle_note)(struct plugin_instance *plugin, int channel, int note, int velocity);
    void (*handle_cc)(struct plugin_instance *plugin, int channel, int cc, int value);

    /* Optional pitch modulation from CC1 (mod wheel) */
    void (*handle_pitch_mod)(struct plugin_instance *plugin, float semitones);

    /* Metadata */
    param_info_t *params;
    int num_params;
} plugin_vtable_t;

/* Plugin instance structure */
typedef struct plugin_instance {
    plugin_vtable_t vtable; /* Virtual function table */
    char *name;              /* Plugin name */
    void *user_data;         /* Plugin private state */
} plugin_instance_t;

/* Macro for export symbol in plugin shared library
 *
 * Every plugin must declare a function returning its instance
 * using this macro so the plugin loader can create it.
 */
#define PLUGIN_EXPORT(name) \
    plugin_instance_t *plugin_create() { \
        return &name; \
    }

#endif /* PLUGIN_API_H */