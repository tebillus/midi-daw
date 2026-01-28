/* Plugin System Implementation
 *
 * Dynamic loading of shared library plugins with hot-swapping support.
 */

#include "plugin_system.h"
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

/* Function: plugin_init
 * Purpose: Initialize plugin manager
 * Parameters: mgr (plugin manager), capacity (max plugins to hold)
 * Returns: 0 on success, negative on allocation failure
 */
int plugin_init(plugin_manager_t *mgr, int capacity)
{
    /* Allocate plugin array */
    mgr->plugins = calloc(capacity, sizeof(plugin_instance_t_struct));
    if (!mgr->plugins) {
        return -1;
    }

    /* Initialize state */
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

    /* Find empty slot */
    for (idx = 0; idx < mgr->capacity; idx++) {
        if (mgr->plugins[idx].path == NULL) {
            break;
        }
    }

    if (idx >= mgr->capacity) {
        return -1;
    }

    /* Open shared library */
    void *handle = dlopen(path, RTLD_NOW);
    if (!handle) {
        return -1;
    }

    /* Get plugin_create symbol */
    plugin_instance_t *(*plugin_create)(void) = dlsym(handle, "plugin_create");
    if (!plugin_create) {
        dlclose(handle);
        return -1;
    }

    /* Create plugin instance */
    plugin_instance_t *desc = plugin_create();
    if (!desc) {
        dlclose(handle);
        return -1;
    }

    /* Initialize plugin if init function provided */
    if (desc->vtable.init) {
        int err = desc->vtable.init(desc);
        if (err < 0) {
            dlclose(handle);
            return -1;
        }
    }

    /* Store plugin instance */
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

    /* Call plugin cleanup */
    if (plug->desc && plug->desc->vtable.cleanup) {
        plug->desc->vtable.cleanup(plug->desc);
    }

    /* Close shared library */
    if (plug->handle) {
        dlclose(plug->handle);
        plug->handle = NULL;
    }

    /* Free strings and clear state */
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

    /* Unload old plugin */
    plugin_unload(mgr, idx);

    /* Load new plugin */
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
    /* Find first loaded plugin from current index */
    int idx = mgr->current_idx;

    /* Search forward for loaded plugin */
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

    /* Find next loaded plugin */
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

    /* Find previous loaded plugin */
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
    /* Unload all plugins */
    for (int i = 0; i < mgr->capacity; i++) {
        if (mgr->plugins[i].path) {
            plugin_unload(mgr, i);
        }
    }

    /* Free plugin array */
    free(mgr->plugins);
    mgr->plugins = NULL;
    mgr->count = 0;
    mgr->capacity = 0;

    return 0;
}