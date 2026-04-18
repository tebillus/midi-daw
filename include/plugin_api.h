/* Plugin API - Standardized interface for MIDI DAW plugins and mapping presets
 *
 * This file defines the ABI that all plugins and mapping presets must implement
 * to work with the modular DAW system. Both are shared libraries (.so files)
 * that can be loaded and hot-swapped at runtime.
 *
 * Version 1.0
 */

#ifndef PLUGIN_API_H
#define PLUGIN_API_H

#include <stdint.h>

/* --- Plugin ABI --- */

/* API version for compatibility checking */
#define PLUGIN_API_VERSION 1

/* Parameter types for plugin controls */
typedef enum {
    PARAM_TYPE_FLOAT = 0,
    PARAM_TYPE_INT = 1,
    PARAM_TYPE_BOOL = 2
} param_type_t;

/* Parameter metadata for UI/routing */
typedef struct {
    char *name;
    param_type_t type;
    float min;
    float max;
    float default_val;
} param_info_t;

/* Forward declaration for plugin instance */
struct plugin_instance;

/* Plugin virtual function table - all callbacks */
typedef struct {
    int (*init)(struct plugin_instance *plugin);
    void (*cleanup)(struct plugin_instance *plugin);
    void (*process)(struct plugin_instance *plugin, float *output, int frames);
    void (*set_param)(struct plugin_instance *plugin, int id, float value);
    float (*get_param)(struct plugin_instance *plugin, int id);
    void (*handle_note)(struct plugin_instance *plugin, int channel, int note, int velocity);
    void (*handle_cc)(struct plugin_instance *plugin, int channel, int cc, int value);
    void (*handle_pitch_mod)(struct plugin_instance *plugin, float semitones);
    param_info_t *params;
    int num_params;
} plugin_vtable_t;

/* Plugin instance structure */
typedef struct plugin_instance {
    plugin_vtable_t vtable;
    char *name;
    void *user_data;
} plugin_instance_t;

/* Macro for export symbol in plugin shared library */
#define PLUGIN_EXPORT(name) \
    plugin_instance_t *plugin_create() { \
        return &name; \
    }

/* --- Mapping Preset ABI --- */

/* API version for mapping preset compatibility checking */
#define MAPPING_API_VERSION 1

/* Function: mapping_get_name
 * Purpose: Return human-readable name for this mapping preset
 * Returns: Static string pointer
 */
const char *mapping_get_name(void);

/* Function: mapping_get_api_version
 * Purpose: Return the mapping API version for compatibility checking
 * Returns: API version number
 */
int mapping_get_api_version(void);

/* Function: mapping_apply
 * Purpose: Register CC and PC event handlers with the midi context
 * Parameters: midi (midi context), plugins (plugin manager)
 * Returns: 0 on success, negative on failure
 */
int mapping_apply(void *midi, void *plugins);

/* Function: mapping_unapply
 * Purpose: Unregister handlers and cleanup mapping resources
 * Parameters: midi (midi context)
 * Returns: 0 on success
 */
int mapping_unapply(void *midi);

#endif /* PLUGIN_API_H */