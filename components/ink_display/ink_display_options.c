/* Design: docs/design/display/display.md */
#include "ink_display_internal.h"

#include <string.h>

/* Default options (display.md, options and report section).
 * REVIEW(display): defaults are not measured yet; tune them with the bench firmware. */
#define DEFAULT_WEIGHT_TEXT      1
#define DEFAULT_WEIGHT_UI        2
#define DEFAULT_WEIGHT_PAGE      1
#define DEFAULT_AUTO_UI_PERCENT  10
#define DEFAULT_DEBT_LIGHT       2
#define DEFAULT_DEBT_PAGE        6
#define DEFAULT_DEBT_UI_MAX      5
#define DEFAULT_DEBT_CEILING     8
#define DEFAULT_DEBT_CEILING_MAX 15
#define DEFAULT_ACTIVE_MS        2000
/* NOTE: stages 1-2 off by default: on BB0 (2026-11-12) cleanup edge left grey columns that cleanup strong did not fully erase. */
#define DEFAULT_EDGE_MS      0
#define DEFAULT_LIGHT_MS     0
#define DEFAULT_STRONG_MS    20000
#define DEFAULT_POWER_OFF_MS 4000
#define DEFAULT_FAST_LIMIT   4

/* UI debt alone must reach neither the ceiling nor the PAGE limit. */
static_assert(DEFAULT_DEBT_UI_MAX < DEFAULT_DEBT_PAGE && DEFAULT_DEBT_UI_MAX <= DEFAULT_DEBT_CEILING);

static ink_display_preset_t default_preset(const ink_hal_display_preset_default_t *preset_default) {
    ink_display_preset_t preset = {.config = preset_default->config};
    preset.band_count           = preset_default->band_count < INK_DISPLAY_MAX_BANDS ? preset_default->band_count : INK_DISPLAY_MAX_BANDS;
    memcpy(preset.bands, preset_default->bands, preset.band_count * sizeof(preset.bands[0]));
    return preset;
}

ink_display_options_t ink_display_default_options(const ink_hal_display_capabilities_t *capabilities) {
    ink_display_options_t options = {
        .auto_ui_percent  = DEFAULT_AUTO_UI_PERCENT,
        .debt_light       = DEFAULT_DEBT_LIGHT,
        .debt_page        = DEFAULT_DEBT_PAGE,
        .debt_ui_max      = DEFAULT_DEBT_UI_MAX,
        .debt_ceiling     = DEFAULT_DEBT_CEILING,
        .debt_ceiling_max = DEFAULT_DEBT_CEILING_MAX,
        .active_ms        = DEFAULT_ACTIVE_MS,
        .edge_ms          = DEFAULT_EDGE_MS,
        .light_ms         = DEFAULT_LIGHT_MS,
        .strong_ms        = DEFAULT_STRONG_MS,
        .power_off_ms     = DEFAULT_POWER_OFF_MS,
        .fast_limit       = DEFAULT_FAST_LIMIT,
    };
    if (capabilities == nullptr || capabilities->draw_defaults == nullptr || capabilities->cleanup_defaults == nullptr) { return options; }
    static const uint8_t debt_weights[INK_DISPLAY_INTENT_COUNT] = {
        [INK_DISPLAY_INTENT_TEXT] = DEFAULT_WEIGHT_TEXT,
        [INK_DISPLAY_INTENT_UI]   = DEFAULT_WEIGHT_UI,
        [INK_DISPLAY_INTENT_PAGE] = DEFAULT_WEIGHT_PAGE,
    };
    for (int intent = INK_DISPLAY_INTENT_TEXT; intent < INK_DISPLAY_INTENT_COUNT; intent++) {
        options.draw_presets[intent] = (ink_display_draw_preset_t){
            .preset      = default_preset(&capabilities->draw_defaults[intent]),
            .debt_weight = debt_weights[intent],
            /* UI only: a text page sets thousands of edge flags, and the edge center cleanup then speckles the whole page */
            .marks_edges = intent == INK_DISPLAY_INTENT_UI,
        };
    }
    for (int cleanup = INK_DISPLAY_CLEANUP_STRONG; cleanup < INK_DISPLAY_CLEANUP_COUNT; cleanup++) {
        options.cleanup_presets[cleanup] = default_preset(&capabilities->cleanup_defaults[cleanup]);
    }
    if (capabilities->strong_push_default != nullptr) { options.strong_push = default_preset(capabilities->strong_push_default); }
    return options;
}

ink_display_policy_config_t display_policy_config(const ink_hal_display_capabilities_t *capabilities,
                                                  const ink_display_options_t          *options) {
    ink_display_policy_config_t config = {
        .width            = capabilities->width,
        .height           = capabilities->height,
        .x_align          = capabilities->x_align,
        .auto_ui_percent  = options->auto_ui_percent,
        .debt_light       = options->debt_light,
        .debt_page        = options->debt_page,
        .debt_ui_max      = options->debt_ui_max,
        .debt_ceiling     = options->debt_ceiling,
        .debt_ceiling_max = options->debt_ceiling_max,
        .active_ms        = options->active_ms,
        .edge_ms          = options->edge_ms,
        .light_ms         = options->light_ms,
        .strong_ms        = options->strong_ms,
        .fast_limit       = options->fast_limit,
    };
    for (int intent = INK_DISPLAY_INTENT_TEXT; intent < INK_DISPLAY_INTENT_COUNT; intent++) {
        config.debt_weights[intent] = options->draw_presets[intent].debt_weight;
        config.marks_edges[intent]  = options->draw_presets[intent].marks_edges;
    }
    return config;
}

static bool bands_valid(const ink_display_preset_t *preset) {
    return preset->band_count > 0 && preset->band_count <= INK_DISPLAY_MAX_BANDS;
}

/* One pixel of pixel_state for the scratch policy state of display_options_valid(). Only the main task calls display_options_valid()
 * (ink_display_set_options and ink_display_start), so this scratch memory is never shared. */
static uint8_t s_probe_pixel;

/* Try the policy config on a scratch state: same checks as when it is applied. */
bool display_options_valid(const ink_display_options_t *options, const ink_hal_display_capabilities_t *capabilities) {
    for (int intent = INK_DISPLAY_INTENT_TEXT; intent < INK_DISPLAY_INTENT_COUNT; intent++) {
        if (!bands_valid(&options->draw_presets[intent].preset)) { return false; }
    }
    for (int cleanup = INK_DISPLAY_CLEANUP_STRONG; cleanup < INK_DISPLAY_CLEANUP_COUNT; cleanup++) {
        if (!bands_valid(&options->cleanup_presets[cleanup])) { return false; }
    }
    if (options->strong_push.band_count > INK_DISPLAY_MAX_BANDS) { return false; } /* 0 = no push pass */
    ink_display_policy_state_t        probe;
    const ink_display_policy_config_t config = display_policy_config(capabilities, options);
    ink_display_policy_config_t       one    = config;
    one.width                                = 1;
    one.height                               = 1;
    return config.width > 0 && config.height > 0 && ink_display_policy_init(&probe, &one, &s_probe_pixel) == INK_DISPLAY_POLICY_OK;
}
