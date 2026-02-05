/* Mapping Preset System - Hot-swappable MIDI mapping presets
 *
 * This module loads mapping presets from shared libraries (.so files) at runtime
 * using dlopen/dlsym. Supports hot-swapping and CC/PC event routing.
 *
 * Features:
 * - Load/unload mapping presets dynamically
 * - Hot-swapping without restarting the app
 * - Keyboard control (F1-F12) for switching mappings
 * - CC event routing to plugin parameters
 * - PC event routing to plugin selection
 */

#ifndef MAPPING_COMMON_H
#define MAPPING_COMMON_H

#include <alsa/asoundlib.h>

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

#endif /* MAPPING_COMMON_H */
