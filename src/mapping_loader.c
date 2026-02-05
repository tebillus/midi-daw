/* Mapping Loader Implementation - Runtime loading of mapping presets
 *
 * Handles dlopen/dlsym for shared library loading and hot-swapping.
 */

#include "mapping_loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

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

    /* Unload current mapping first */
    if (mgr->loaded && mgr->current_idx >= 0) {
        mapping_instance_t *mapping = &mgr->mappings[mgr->current_idx];
        int (*unapply_fn)(void *) = dlsym(mapping->handle, "mapping_unapply");
        if (unapply_fn) {
            unapply_fn(NULL);  /* NULL midi context since we're shutting down */
        }
    }

    /* Close all library handles */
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

    /* Close current handle */
    if (mapping->handle) {
        dlclose(mapping->handle);
    }

    /* Reopen library */
    void *new_handle = dlopen(mapping->path, RTLD_NOW);
    if (!new_handle) {
        fprintf(stderr, "Failed to reload mapping %s: %s\n", mapping->name, dlerror());
        return -2;
    }

    mapping->handle = new_handle;

    /* Reapply if this was the current mapping */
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

/* Function: mapping_get_name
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
