/* Plugin System - Dynamic runtime plugin loading and management
 *
 * This module loads plugins from shared libraries (.so files) at runtime
 * using dlopen/dlsym. Supports hot-swapping and version checking.
 *
 * Features:
 * - Load/unload plugins dynamically
 * - Hot-swapping without restarting the app
 * - Keyboard control (F1-F12) for switching plugins
 */

#ifndef PLUGIN_SYSTEM_H
#define PLUGIN_SYSTEM_H

#include "../include/plugin_api.h"

/* Maximum number of plugin slots */
#define MAX_PLUGINS 16

/* Plugin instance structure
 *
 * Stores state for one loaded plugin (shared library).
 * Built on top of plugin_instance_t from plugin_api.h
 */
typedef struct {
    void *handle;                  /* dlopen handle for shared library */
    char *path;                    /* Path to plugin .so file */
    char *name;                    /* Plugin name */
    int version;                   /* Plugin API version */
    plugin_instance_t *desc;      /* Plugin descriptor from plugin_create() */
} plugin_instance_t_struct;

/* Plugin manager structure
 *
 * Manages the pool of loaded plugins and current selection.
 */
typedef struct {
    plugin_instance_t_struct *plugins; /* Array of loaded plugins */
    int capacity;                   /* Maximum plugins (MAX_PLUGINS) */
    int count;                     /* Currently loaded plugins */
    int current_idx;               /* Currently active plugin index */
} plugin_manager_t;

/* Function: plugin_init
 * Purpose: Initialize plugin manager
 * Parameters: mgr (plugin manager), capacity (max plugins to hold)
 * Returns: 0 on success, negative on allocation failure
 */
int plugin_init(plugin_manager_t *mgr, int capacity);

/* Function: plugin_load
 * Purpose: Load a plugin from shared library file
 * Parameters: mgr (plugin manager), path (path to .so file)
 * Returns: plugin index on success, negative on failure
 */
int plugin_load(plugin_manager_t *mgr, const char *path);

/* Function: plugin_unload
 * Purpose: Unload plugin and free resources
 * Parameters: mgr (plugin manager), idx (plugin index)
 * Returns: 0 on success, negative on failure
 */
int plugin_unload(plugin_manager_t *mgr, int idx);

/* Function: plugin_reload
 * Purpose: Hot-swap plugin reload (unload and load again)
 * Parameters: mgr (plugin manager), idx (plugin index to reload)
 * Returns: 0 on success, negative on failure
 */
int plugin_reload(plugin_manager_t *mgr, int idx);

/* Function: plugin_get_current
 * Purpose: Get currently active plugin instance
 * Parameters: mgr (plugin manager)
 * Returns: pointer to current plugin, NULL if none loaded
 */
plugin_instance_t_struct *plugin_get_current(plugin_manager_t *mgr);

/* Function: plugin_next
 * Purpose: Switch to next plugin (wraps around)
 * Parameters: mgr (plugin manager)
 * Returns: 0 on success
 */
int plugin_next(plugin_manager_t *mgr);

/* Function: plugin_prev
 * Purpose: Switch to previous plugin (wraps around)
 * Parameters: mgr (plugin manager)
 * Returns: 0 on success
 */
int plugin_prev(plugin_manager_t *mgr);

/* Function: plugin_select
 * Purpose: Select a specific plugin by index
 * Parameters: mgr (plugin manager), idx (plugin slot index)
 * Returns: 0 on success, negative on invalid index
 */
int plugin_select(plugin_manager_t *mgr, int idx);

/* Function: plugin_cleanup
 * Purpose: Release all plugin resources and manager
 * Parameters: mgr (plugin manager)
 * Returns: 0 on success
 */
int plugin_cleanup(plugin_manager_t *mgr);

#endif /* PLUGIN_SYSTEM_H */