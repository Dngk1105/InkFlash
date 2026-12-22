/* Design: docs/design/display/display.md */
#include "ink_display_policy_internal.hpp"

#include <algorithm>
#include <cstring>

using namespace ink::policy;

namespace {

bool config_valid(const Config &config) {
    return config.width != 0
        && config.height != 0
        && config.x_align != 0
        && config.auto_ui_percent <= 100
        && config.debt_light != 0
        && config.debt_ui_max <= INK_DISPLAY_POLICY_MAX_DEBT
        && config.debt_ceiling != 0
        && config.debt_ceiling <= config.debt_ceiling_max
        && config.debt_ceiling_max <= INK_DISPLAY_POLICY_MAX_DEBT
        && config.debt_weights[INK_DISPLAY_INTENT_TEXT] <= INK_DISPLAY_POLICY_MAX_DEBT
        && config.debt_weights[INK_DISPLAY_INTENT_UI] <= INK_DISPLAY_POLICY_MAX_DEBT
        && config.debt_weights[INK_DISPLAY_INTENT_PAGE] <= INK_DISPLAY_POLICY_MAX_DEBT;
}

} // namespace

namespace ink::policy {

size_t pixel_count(const Config &config) {
    return static_cast<size_t>(config.width) * config.height;
}

/* Every pixel: debt 0, no edge flag; restart the cleanup stages and the cleanup fast count. */
void clear_pixels(State &state) {
    std::memset(state.priv.pixel_state, 0, pixel_count(state.priv.config));
    state.priv.fast_count    = 0;
    state.priv.flagged_count = 0;
    state.priv.max_debt      = 0;
}

} // namespace ink::policy

ink_display_policy_error_t ink_display_policy_init(ink_display_policy_state_t *state, const ink_display_policy_config_t *config,
                                                   uint8_t *pixel_state) {
    if (state == nullptr || config == nullptr || pixel_state == nullptr || !config_valid(*config)) {
        return INK_DISPLAY_POLICY_ERROR_ARGUMENT;
    }
    *state                  = {};
    state->priv.config      = *config;
    state->priv.pixel_state = pixel_state;
    state->priv.ceiling     = config->debt_ceiling;
    clear_pixels(*state);
    return INK_DISPLAY_POLICY_OK;
}

ink_display_policy_error_t ink_display_policy_set_config(ink_display_policy_state_t *state, const ink_display_policy_config_t *config) {
    if (state == nullptr || config == nullptr || !config_valid(*config)) { return INK_DISPLAY_POLICY_ERROR_ARGUMENT; }
    const Config &old = state->priv.config;
    if (config->width != old.width || config->height != old.height || config->x_align != old.x_align) {
        return INK_DISPLAY_POLICY_ERROR_ARGUMENT;
    }
    state->priv.config  = *config;
    state->priv.ceiling = std::clamp(state->priv.ceiling, config->debt_ceiling, config->debt_ceiling_max);
    return INK_DISPLAY_POLICY_OK;
}

void ink_display_policy_invalidate(ink_display_policy_state_t *state) {
    if (state == nullptr) { return; }
    state->priv.shown_valid = false;
    state->priv.after_wake  = false;
}

void ink_display_policy_assume_shown(ink_display_policy_state_t *state) {
    if (state == nullptr) { return; }
    state->priv.shown_valid = true;
    state->priv.after_wake  = true;
}

uint8_t ink_display_policy_max_debt(const ink_display_policy_state_t *state) {
    return state == nullptr ? 0 : state->priv.max_debt;
}

uint32_t ink_display_policy_flagged_count(const ink_display_policy_state_t *state) {
    return state == nullptr ? 0 : state->priv.flagged_count;
}

uint8_t ink_display_policy_ceiling(const ink_display_policy_state_t *state) {
    return state == nullptr ? 0 : state->priv.ceiling;
}

uint32_t ink_display_policy_power_off_wait_ms(bool power_on, uint32_t power_off_ms, uint32_t last_drive_ms, uint32_t now_ms) {
    if (!power_on || power_off_ms == 0) { return INK_DISPLAY_POLICY_WAIT_FOREVER; }
    const uint32_t idle_ms = now_ms - last_drive_ms;
    return idle_ms >= power_off_ms ? 0 : power_off_ms - idle_ms;
}
