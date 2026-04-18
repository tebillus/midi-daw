/* Modules - Dynamic runtime loading of plugins and mapping presets
 *
 * Handles dlopen/dlsym for both plugin and mapping shared libraries.
 * Supports hot-swapping and version checking for both module types.
 */

#include "daw.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

/* ============================================================
 * Plugin System
 * ============================================================ */

/* Function: plugin_init
 * Purpose: Initialize plugin manager
 * Parameters: mgr (plugin manager), capacity (max plugins to hold)
 * Returns: 0 on success, negative on allocation failure
 */
int plugin_init(plugin_manager_t *mgr, int capacity)
{
    mgr->plugins = calloc(capacity, sizeof(plugin_instance_t_struct));
    if (!mgr->plugins) {
        return -1;
    }

    mgr->capacity = capacity;
    mgr->count = 0;
    mgr->current_idx = 0;

    return 0;
}

/* Function: plugin_load
 * Purpose: Load a plugin from shared library file
 * Parameters: mgr (plugin manager), path (path to .so file)
 * Returns: plugin index on success, negative on failure
 */
int plugin_load(plugin_manager_t *mgr, const char *path)
{
    int idx;

    for (idx = 0; idx < mgr->capacity; idx++) {
        if (mgr->plugins[idx].path == NULL) {
            break;
        }
    }

    if (idx >= mgr->capacity) {
        return -1;
    }

    void *handle = dlopen(path, RTLD_NOW);
    if (!handle) {
        return -1;
    }

    plugin_instance_t *(*plugin_create)(void) = dlsym(handle, "plugin_create");
    if (!plugin_create) {
        dlclose(handle);
        return -1;
    }

    plugin_instance_t *desc = plugin_create();
    if (!desc) {
        dlclose(handle);
        return -1;
    }

    if (desc->vtable.init) {
        int err = desc->vtable.init(desc);
        if (err < 0) {
            dlclose(handle);
            return -1;
        }
    }

    mgr->plugins[idx].handle = handle;
    mgr->plugins[idx].path = strdup(path);
    mgr->plugins[idx].name = strdup(desc->name);
    mgr->plugins[idx].version = 1;
    mgr->plugins[idx].desc = desc;

    mgr->count++;
    return idx;
}

/* Function: plugin_unload
 * Purpose: Unload a specific plugin
 * Parameters: mgr (plugin manager), idx (plugin index)
 * Returns: 0 on success, negative on failure
 */
int plugin_unload(plugin_manager_t *mgr, int idx)
{
    if (idx < 0 || idx >= mgr->capacity || !mgr->plugins[idx].path) {
        return -1;
    }

    plugin_instance_t_struct *plug = &mgr->plugins[idx];

    if (plug->desc && plug->desc->vtable.cleanup) {
        plug->desc->vtable.cleanup(plug->desc);
    }

    if (plug->handle) {
        dlclose(plug->handle);
        plug->handle = NULL;
    }

    free(plug->path);
    plug->path = NULL;
    free(plug->name);
    plug->name = NULL;
    plug->desc = NULL;

    mgr->count--;

    return 0;
}

/* Function: plugin_reload
 * Purpose: Hot-swap plugin reload (unload and load again)
 * Parameters: mgr (plugin manager), idx (plugin index to reload)
 * Returns: 0 on success, negative on failure
 */
int plugin_reload(plugin_manager_t *mgr, int idx)
{
    if (idx < 0 || idx >= mgr->capacity || !mgr->plugins[idx].path) {
        return -1;
    }

    char *path = strdup(mgr->plugins[idx].path);
    if (!path) {
        return -1;
    }

    plugin_unload(mgr, idx);

    int err = plugin_load(mgr, path);
    free(path);

    return (err < 0) ? -1 : 0;
}

/* Function: plugin_get_current
 * Purpose: Get the currently active plugin instance
 * Parameters: mgr (plugin manager)
 * Returns: pointer to plugin descriptor, NULL if none loaded
 */
plugin_instance_t_struct *plugin_get_current(plugin_manager_t *mgr)
{
    int idx = mgr->current_idx;

    for (int i = 0; i < mgr->capacity; i++) {
        int check_idx = (idx + i) % mgr->capacity;
        if (mgr->plugins[check_idx].path) {
            return &mgr->plugins[check_idx];
        }
    }

    return NULL;
}

/* Function: plugin_next
 * Purpose: Switch to next loaded plugin (wraps around)
 * Parameters: mgr (plugin manager)
 * Returns: 0 on success
 */
int plugin_next(plugin_manager_t *mgr)
{
    if (mgr->count == 0) {
        return 0;
    }

    for (int i = 1; i <= mgr->capacity; i++) {
        int next_idx = (mgr->current_idx + i) % mgr->capacity;
        if (mgr->plugins[next_idx].path) {
            mgr->current_idx = next_idx;
            return 0;
        }
    }

    return 0;
}

/* Function: plugin_prev
 * Purpose: Switch to previous loaded plugin (wraps around)
 * Parameters: mgr (plugin manager)
 * Returns: 0 on success
 */
int plugin_prev(plugin_manager_t *mgr)
{
    if (mgr->count == 0) {
        return 0;
    }

    for (int i = 1; i <= mgr->capacity; i++) {
        int prev_idx = (mgr->current_idx - i + mgr->capacity) % mgr->capacity;
        if (mgr->plugins[prev_idx].path) {
            mgr->current_idx = prev_idx;
            return 0;
        }
    }

    return 0;
}

/* Function: plugin_select
 * Purpose: Select a specific plugin by slot index
 * Parameters: mgr (plugin manager), idx (target index)
 * Returns: 0 on success, negative on invalid index
 */
int plugin_select(plugin_manager_t *mgr, int idx)
{
    if (idx < 0 || idx >= mgr->capacity || !mgr->plugins[idx].path) {
        return -1;
    }

    mgr->current_idx = idx;
    return 0;
}

/* Function: plugin_cleanup
 * Purpose: Release all plugin resources
 * Parameters: mgr (plugin manager)
 * Returns: 0 on success
 */
int plugin_cleanup(plugin_manager_t *mgr)
{
    for (int i = 0; i < mgr->capacity; i++) {
        if (mgr->plugins[i].path) {
            plugin_unload(mgr, i);
        }
    }

    free(mgr->plugins);
    mgr->plugins = NULL;
    mgr->count = 0;
    mgr->capacity = 0;

    return 0;
}

/* ============================================================
 * Mapping Loader
 * ============================================================ */

/* Function: mapping_init
 * Purpose: Initialize mapping manager
 * Parameters: mgr (mapping manager), capacity (max mappings)
 * Returns: 0 on success, negative on allocation failure
 */
int mapping_init(mapping_manager_t *mgr, int capacity)
{
    mgr->mappings = calloc(capacity, sizeof(mapping_instance_t));
    if (!mgr->mappings) {
        return -1;
    }

    mgr->capacity = capacity;
    mgr->count = 0;
    mgr->current_idx = -1;
    mgr->loaded = 0;

    return 0;
}

/* Function: mapping_cleanup
 * Purpose: Cleanup mapping manager and unload all mappings
 * Parameters: mgr (mapping manager)
 * Returns: 0 on success
 */
int mapping_cleanup(mapping_manager_t *mgr)
{
    if (!mgr || !mgr->mappings) {
        return 0;
    }

    if (mgr->loaded && mgr->current_idx >= 0) {
        mapping_instance_t *mapping = &mgr->mappings[mgr->current_idx];
        int (*unapply_fn)(void *) = dlsym(mapping->handle, "mapping_unapply");
        if (unapply_fn) {
            unapply_fn(NULL);
        }
    }

    for (int i = 0; i < mgr->count; i++) {
        if (mgr->mappings[i].handle) {
            dlclose(mgr->mappings[i].handle);
        }
        free(mgr->mappings[i].path);
        free(mgr->mappings[i].name);
    }

    free(mgr->mappings);
    mgr->mappings = NULL;
    mgr->count = 0;
    mgr->capacity = 0;
    mgr->current_idx = -1;
    mgr->loaded = 0;

    return 0;
}

/* Function: mapping_load
 * Purpose: Load a mapping preset from shared library file
 * Parameters: mgr (mapping manager), path (path to .so file)
 * Returns: mapping index on success, negative on failure
 */
int mapping_load(mapping_manager_t *mgr, const char *path)
{
    if (mgr->count >= mgr->capacity) {
        return -1;
    }

    void *handle = dlopen(path, RTLD_NOW);
    if (!handle) {
        fprintf(stderr, "Failed to load mapping %s: %s\n", path, dlerror());
        return -2;
    }

    const char *(*get_name)(void) = dlsym(handle, "mapping_get_name");
    int (*get_version)(void) = dlsym(handle, "mapping_get_api_version");

    if (!get_name || !get_version) {
        fprintf(stderr, "Missing required symbols in %s\n", path);
        dlclose(handle);
        return -3;
    }

    int version = get_version();
    if (version != MAPPING_API_VERSION) {
        fprintf(stderr, "API version mismatch in %s: expected %d, got %d\n",
                path, MAPPING_API_VERSION, version);
        dlclose(handle);
        return -4;
    }

    mapping_instance_t *mapping = &mgr->mappings[mgr->count];
    mapping->handle = handle;
    mapping->path = strdup(path);
    mapping->name = strdup(get_name());

    if (!mapping->path || !mapping->name) {
        free(mapping->path);
        free(mapping->name);
        dlclose(handle);
        return -5;
    }

    return mgr->count++;
}

/* Function: mapping_activate
 * Purpose: Activate a mapping preset (unload current, load new)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager), idx (mapping index)
 * Returns: 0 on success, negative on failure
 */
int mapping_activate(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins, int idx)
{
    if (idx < 0 || idx >= mgr->count) {
        return -1;
    }

    mapping_instance_t *mapping = &mgr->mappings[idx];

    int (*apply_fn)(void *, void *) = dlsym(mapping->handle, "mapping_apply");
    if (!apply_fn) {
        fprintf(stderr, "No mapping_apply function in %s\n", mapping->name);
        return -2;
    }

    if (mgr->loaded) {
        int (*unapply_fn)(void *) = dlsym(mapping->handle, "mapping_unapply");
        if (unapply_fn) {
            unapply_fn(midi);
        }
    }

    int result = apply_fn(midi, plugins);
    if (result == 0) {
        mgr->current_idx = idx;
        mgr->loaded = 1;
    }

    return result;
}

/* Function: mapping_reload
 * Purpose: Hot-swap mapping reload (unload and load again)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager), idx (mapping index)
 * Returns: 0 on success, negative on failure
 */
int mapping_reload(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins, int idx)
{
    if (idx < 0 || idx >= mgr->count) {
        return -1;
    }

    mapping_instance_t *mapping = &mgr->mappings[idx];

    if (mapping->handle) {
        dlclose(mapping->handle);
    }

    void *new_handle = dlopen(mapping->path, RTLD_NOW);
    if (!new_handle) {
        fprintf(stderr, "Failed to reload mapping %s: %s\n", mapping->name, dlerror());
        return -2;
    }

    mapping->handle = new_handle;

    if (mgr->current_idx == idx) {
        return mapping_activate(mgr, midi, plugins, idx);
    }

    return 0;
}

/* Function: mapping_next
 * Purpose: Switch to next mapping preset (circular)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager)
 * Returns: 0 on success, negative on failure
 */
int mapping_next(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins)
{
    if (mgr->count == 0) {
        return -1;
    }

    int next_idx = (mgr->current_idx + 1) % mgr->count;
    return mapping_activate(mgr, midi, plugins, next_idx);
}

/* Function: mapping_prev
 * Purpose: Switch to previous mapping preset (circular)
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager)
 * Returns: 0 on success, negative on failure
 */
int mapping_prev(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins)
{
    if (mgr->count == 0) {
        return -1;
    }

    int prev_idx = (mgr->current_idx - 1 + mgr->count) % mgr->count;
    return mapping_activate(mgr, midi, plugins, prev_idx);
}

/* Function: mapping_select
 * Purpose: Select a specific mapping by index
 * Parameters: mgr (mapping manager), midi (midi context), plugins (plugin manager), idx (mapping slot index)
 * Returns: 0 on success, negative on invalid index
 */
int mapping_select(mapping_manager_t *mgr, midi_context_t *midi, plugin_manager_t *plugins, int idx)
{
    if (idx < 0 || idx >= mgr->count) {
        return -1;
    }

    return mapping_activate(mgr, midi, plugins, idx);
}

/* Function: mapping_get_current
 * Purpose: Get currently active mapping
 * Parameters: mgr (mapping manager)
 * Returns: Pointer to current mapping instance or NULL
 */
mapping_instance_t *mapping_get_current(mapping_manager_t *mgr)
{
    if (!mgr || mgr->current_idx < 0 || mgr->current_idx >= mgr->count) {
        return NULL;
    }
    return &mgr->mappings[mgr->current_idx];
}

/* Function: mapping_get_name_by_idx
 * Purpose: Get mapping name by index
 * Parameters: mgr (mapping manager), idx (mapping index)
 * Returns: Mapping name or NULL
 */
const char *mapping_get_name_by_idx(mapping_manager_t *mgr, int idx)
{
    if (!mgr || idx < 0 || idx >= mgr->count) {
        return NULL;
    }
    return mgr->mappings[idx].name;
}