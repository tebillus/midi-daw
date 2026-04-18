# MIDI DAW - Code Style Guidelines


## Purpose
This document outlines the coding style for the MIDI DAW project to maintain: Consistent modular architecture; Simple, readable code; Easy maintenance and extension


## General Principles


### Modularity
Each module has a single well-defined responsibility; Modules communicate through clean interfaces; No circular dependencies


### Simplicity
Avoid unnecessary complexity; Use data structures over branching where possible; Keep functions focused and short


### Documentation
All functions MUST have a comment explaining what they do and what they return; Complex logic MUST have inline comments explaining the approach


## Commenting Style
Use /* multi-line style */ for all comments; Maintain consistent indent alignment in multi-line comments


### Function Comment Format
/* Function: name_of_function
 * Purpose: What this function does
 * Parameters: param1 (description), param2 (description)
 * Returns: 0 on success, negative error code on failure
 */


## File Organization
Header files (.h) contain: Public interfaces; Struct definitions; Function prototypes

Source files (.c) contain: Private data structures; Implementation details


## Naming Conventions
snake_case for functions and variables; ALL_CAPS for constants; _t suffix for typedef structs


## Error Handling
Return 0 for success; Return negative values for errors; Use descriptive error codes


## Example
/* Function: audio_init
 * Purpose: Initialize ALSA PCM audio output device
 * Parameters: ctx (audio context pointer), device (ALSA device name, e.g. "default")
 * Returns: 0 on success, -1 on ALSA open failure
 */
int audio_init(audio_context_t *ctx, const char *device)
{
    /* Open PCM device for playback */
    int err = snd_pcm_open(&ctx->handle, device, SND_PCM_STREAM_PLAYBACK, 0);
    if (err < 0) {
        return -1;
    }
    return 0;
}


## Avoid
Unnecessary branching in favor of dispatch tables; Overly complex one-liners; Comments that repeat the code