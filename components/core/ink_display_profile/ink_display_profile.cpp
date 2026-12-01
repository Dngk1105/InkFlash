/* Design: docs/design/display/display.md */
#include "ink_display_profile.h"

#include <span>

namespace {

/* Band for this temperature: the first with celsius <= max_celsius; above the last band: the last band. */
const ink_display_band_t *band_for(std::span<const ink_display_band_t> bands, int8_t celsius) {
    for (const ink_display_band_t &band : bands) {
        if (celsius <= band.max_celsius) { return &band; }
    }
    return &bands.back();
}

} // namespace

ink_display_profile_pick_t ink_display_profile_pick(const ink_display_profile_info_t *profiles, size_t profile_count,
                                                    const ink_display_band_t *bands, uint8_t band_count, int8_t celsius) {
    ink_display_profile_pick_t pick = {};
    if (bands == nullptr || profiles == nullptr || band_count == 0) { return pick; }
    pick.id = band_for({bands, band_count}, celsius)->profile_id;
    const std::span<const ink_display_profile_info_t> list{profiles, profile_count};
    for (size_t i = 0; i < list.size(); i++) {
        if (list[i].id == pick.id) {
            pick.found = true;
            pick.index = i;
            break;
        }
    }
    return pick;
}

bool ink_display_profile_celsius_trusted(int8_t celsius) {
    return celsius >= INK_DISPLAY_PROFILE_MIN_TRUSTED_CELSIUS && celsius <= INK_DISPLAY_PROFILE_MAX_TRUSTED_CELSIUS;
}
