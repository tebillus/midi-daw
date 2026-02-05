/* Mapping Loader - Runtime loading and management of mapping presets
 *
 * This module loads mapping presets from shared libraries (.so files) at runtime
 * using dlopen/dlsym. Supports hot-swapping similar to plugins.
 */

#ifndef MAPPING_LOADER_H
#define MAPPING_LOADER_H

#include "../mappings/mapping_common.h"
#include "midi_input.h"
#include "plugin_system.h"

#define MAX_MAPPINGS 16

/* Mapping instance structure */
typedef struct {
    void *handle;              /* dlopen handle */
    char *path;                /* Path to .so file */
    char *name;                /* Mapping name */
} mapping_instance_t;

/* Mapping manager structure */
typedef struct {
    mapping_instance_t *mappings;
    int capacity;
    int count;
    int current_idx;
    int loaded;
} mapping_manager_t;

/* Function: mapping_init
 * Purpose: Initialize mapping manager
 * Parameters: mgr (mapping manager), capacity (max mappings)
 * Returns: 0 on success, negative on allocation failure
 */
int mapping_init(mapping_manager_t *mgr, int capacity);

/* Function: mapping_cleanup
 * Purpose: Cleanup mapping manager and unload all mappings
 * Parameters: mgr (mapping manager)
 * Returns: 0 on success
 */
int mapping_cleanup(mapping_manager_t *mgr);

/* Function: mapping_load
 * Purpose: Load a mapping preset from shared library file
 * Parameters: mgr (mapping manager), path (path to .so file)
 * Returns: mapping index on success, negative on failure
 */
int mapping_load(mapping_manager_t *mgr, const char *path);

/* Function: mapping_activate
 * Purpose: Activate a mapping preset (unload current, load new)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager), idx (mapping index)
 * Returns: 0 on success, negative on failure
 */
int mapping_activate(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins, int idx);

/* Function: mapping_reload
 * Purpose: Hot-swap mapping reload (unload and load again)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager), idx (mapping index)
 * Returns: 0 on success, negative on failure
 */
int mapping_reload(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins, int idx);

/* Function: mapping_next
 * Purpose: Switch to next mapping preset (circular)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager)
 * Returns: 0 on success, negative on failure
 */
int mapping_next(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins);

/* Function: mapping_prev
 * Purpose: Switch to previous mapping preset (circular)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager)
 * Returns: 0 on success, negative on failure
 */
int mapping_prev(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins);

/* Function: mapping_select
 * Purpose: Select a specific mapping by index
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager), idx (mapping slot index)
 * Returns: 0 on success, negative on invalid index
 */
int mapping_select(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins, int idx);

/* Function: mapping_get_current
 * Purpose: Get currently active mapping
 * Parameters: mgr (mapping manager)
 * Returns: Pointer to current mapping instance or NULL
 */
mapping_instance_t *mapping_get_current(mapping_manager_t *mgr);

/* Function: mapping_get_name
 * Purpose: Get mapping name by index
 * Parameters: mgr (mapping manager), idx (mapping index)
 * Returns: Mapping name or NULL
 */
const char *mapping_get_name_by_idx(mapping_manager_t *mgr, int idx);

#endif /* MAPPING_LOADER_H */
