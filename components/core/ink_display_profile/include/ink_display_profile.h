/* Design: docs/design/display/display.md */
#pragma once

/*
 * Waveform profile choice of the display task: temperature band -> profile id -> index in the driver's profile
 * list, and the range of temperature readings the display trusts. Pure logic, no state. C API of a C++23 module,
 * for its C caller (display).
 */
#include "ink_display_types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define INK_DISPLAY_PROFILE_MIN_TRUSTED_CELSIUS (-10) /**< readings outside this range are sensor errors */
#define INK_DISPLAY_PROFILE_MAX_TRUSTED_CELSIUS 60

/** Result of one pick. */
typedef struct {
    bool     found; /**< the band's profile id is in `profiles` */
    size_t   index; /**< index into `profiles`; valid when found */
    uint16_t id;    /**< profile id of the matching band; set even when !found, if a band matched */
} ink_display_profile_pick_t;

/**
 * @brief Pick the profile for a temperature: the first band with celsius <= max_celsius, else the last band; then
 *        find its profile id in `profiles`.
 * @par Called from
 * Display task, before each driver draw.
 * @param profiles Profiles the driver offers.
 * @param bands Bands of a preset or of a driver default, ordered by max_celsius.
 * @return found = false when there is no band (band_count 0 or a NULL array) or the band's id is not in `profiles`.
 */
ink_display_profile_pick_t ink_display_profile_pick(const ink_display_profile_info_t *profiles, size_t profile_count,
                                                    const ink_display_band_t *bands, uint8_t band_count, int8_t celsius);

/**
 * @brief Is a reading inside the range the panel works in?
 * @par Called from
 * Display task, after each temperature read.
 * @return true when MIN_TRUSTED_CELSIUS <= celsius <= MAX_TRUSTED_CELSIUS.
 */
bool ink_display_profile_celsius_trusted(int8_t celsius);

#ifdef __cplusplus
}
#endif
