/* Generated from Figma: design/figma/snapshot.json; hash: sha256:82f885f8d4424ff1 */
/* Design: docs/design/figma-to-code.md */
#include "ink_kit.h"

/* ---- Icons and glyphs ---- */

static const uint8_t  s_icon_bluetooth_15_data[30] = {0x00, 0x7E, 0x00, 0x7E, 0x00, 0x7E, 0x03, 0x8E, 0x03, 0x8E,
                                                      0x03, 0x8E, 0x1C, 0x70, 0x1C, 0x70, 0x1C, 0x70, 0xE3, 0x80,
                                                      0xE3, 0x80, 0xE3, 0x80, 0xFC, 0x00, 0xFC, 0x00, 0xFC, 0x00};
const ink_ui_bitmap_t ink_kit_icon_bluetooth_15    = {
       .width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_bluetooth_15_data};
static const uint8_t s_icon_bluetooth_20_data[60] = {
    0x00, 0x0F, 0xF0, 0x00, 0x0F, 0xF0, 0x00, 0x0F, 0xF0, 0x00, 0x0F, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0,
    0xF0, 0x00, 0xF0, 0xF0, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0xF0, 0xF0, 0x00, 0xF0,
    0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xFF, 0x00, 0x00, 0xFF, 0x00, 0x00, 0xFF, 0x00, 0x00, 0xFF, 0x00, 0x00};
const ink_ui_bitmap_t ink_kit_icon_bluetooth_20 = {
    .width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_bluetooth_20_data};
static const uint8_t  s_icon_charging_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0x1C, 0x70, 0x1C, 0x70,
                                                     0x1C, 0x70, 0x1C, 0x70, 0x1C, 0x70, 0x1C, 0x70, 0x00, 0x00,
                                                     0x00, 0x00, 0x00, 0x00, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
const ink_ui_bitmap_t ink_kit_icon_charging_15    = {
       .width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_charging_15_data};
static const uint8_t s_icon_charging_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F,
    0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
const ink_ui_bitmap_t ink_kit_icon_charging_20 = {
    .width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_charging_20_data};
static const uint8_t  s_icon_flashcard_15_data[30] = {0xFF, 0x80, 0xFF, 0x80, 0xFF, 0x80, 0xFF, 0x80, 0xFF, 0x80,
                                                      0xFF, 0x80, 0xFF, 0x8E, 0xFF, 0x8E, 0xFF, 0x8E, 0x00, 0x0E,
                                                      0x00, 0x0E, 0x00, 0x0E, 0x1F, 0xFE, 0x1F, 0xFE, 0x1F, 0xFE};
const ink_ui_bitmap_t ink_kit_icon_flashcard_15    = {
       .width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_flashcard_15_data};
static const uint8_t s_icon_flashcard_20_data[60] = {
    0xFF, 0xF0, 0x00, 0xFF, 0xF0, 0x00, 0xFF, 0xF0, 0x00, 0xFF, 0xF0, 0x00, 0xFF, 0xF0, 0x00, 0xFF, 0xF0, 0x00, 0xFF, 0xF0,
    0x00, 0xFF, 0xF0, 0x00, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0x00, 0x00, 0xF0, 0x00,
    0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x0F, 0xFF, 0xF0, 0x0F, 0xFF, 0xF0, 0x0F, 0xFF, 0xF0, 0x0F, 0xFF, 0xF0};
const ink_ui_bitmap_t ink_kit_icon_flashcard_20 = {
    .width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_flashcard_20_data};
static const uint8_t  s_icon_mic_15_data[30] = {0x1F, 0xF0, 0x1F, 0xF0, 0x1F, 0xF0, 0x03, 0x80, 0x03, 0x80, 0x03, 0x80, 0xE0, 0x0E, 0xE0,
                                                0x0E, 0xE0, 0x0E, 0x1C, 0x70, 0x1C, 0x70, 0x1C, 0x70, 0x03, 0x80, 0x03, 0x80, 0x03, 0x80};
const ink_ui_bitmap_t ink_kit_icon_mic_15 = {.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_mic_15_data};
static const uint8_t  s_icon_mic_20_data[60] = {0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x00, 0xF0, 0x00,
                                                0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0,
                                                0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00,
                                                0x0F, 0x0F, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00};
const ink_ui_bitmap_t ink_kit_icon_mic_20 = {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_mic_20_data};
static const uint8_t  s_icon_music_15_data[30] = {0xE3, 0x8E, 0xE3, 0x8E, 0xE3, 0x8E, 0xE3, 0x8E, 0xE3, 0x8E, 0xE3, 0x8E, 0x03, 0x80, 0x03,
                                                  0x80, 0x03, 0x80, 0xE3, 0x8E, 0xE3, 0x8E, 0xE3, 0x8E, 0xE0, 0x0E, 0xE0, 0x0E, 0xE0, 0x0E};
const ink_ui_bitmap_t ink_kit_icon_music_15    = {
       .width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_music_15_data};
static const uint8_t  s_icon_music_20_data[60] = {0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0,
                                                  0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00,
                                                  0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0,
                                                  0xF0, 0xF0, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0};
const ink_ui_bitmap_t ink_kit_icon_music_20    = {
       .width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_music_20_data};
static const uint8_t  s_icon_offline_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xE0, 0x0E, 0xE0, 0x0E,
                                                    0xE0, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x0E,
                                                    0xE0, 0x0E, 0xE0, 0x0E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
const ink_ui_bitmap_t ink_kit_icon_offline_15    = {
       .width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_offline_15_data};
static const uint8_t s_icon_offline_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00,
    0xF0, 0xF0, 0x00, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00, 0xF0, 0xF0,
    0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
const ink_ui_bitmap_t ink_kit_icon_offline_20 = {
    .width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_offline_20_data};
static const uint8_t  s_icon_settings_15_data[30] = {0xE3, 0xFE, 0xE3, 0xFE, 0xE3, 0xFE, 0x00, 0x00, 0x00, 0x00,
                                                     0x00, 0x00, 0xFF, 0x8E, 0xFF, 0x8E, 0xFF, 0x8E, 0x00, 0x00,
                                                     0x00, 0x00, 0x00, 0x00, 0xE3, 0xFE, 0xE3, 0xFE, 0xE3, 0xFE};
const ink_ui_bitmap_t ink_kit_icon_settings_15    = {
       .width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_settings_15_data};
static const uint8_t s_icon_settings_20_data[60] = {
    0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0};
const ink_ui_bitmap_t ink_kit_icon_settings_20 = {
    .width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_settings_20_data};
static const uint8_t  s_icon_sleep_15_data[30] = {0x1F, 0xF0, 0x1F, 0xF0, 0x1F, 0xF0, 0xE0, 0x0E, 0xE0, 0x0E, 0xE0, 0x0E, 0xE3, 0x8E, 0xE3,
                                                  0x8E, 0xE3, 0x8E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
const ink_ui_bitmap_t ink_kit_icon_sleep_15    = {
       .width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_sleep_15_data};
static const uint8_t  s_icon_sleep_20_data[60] = {0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0xF0, 0x00, 0xF0,
                                                  0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0,
                                                  0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                  0x00, 0x00, 0x00, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
const ink_ui_bitmap_t ink_kit_icon_sleep_20    = {
       .width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_sleep_20_data};
static const uint8_t  s_icon_wifi_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0x00, 0x0E, 0x00, 0x0E, 0x00, 0x0E, 0xE3, 0x8E, 0xE3,
                                                 0x8E, 0xE3, 0x8E, 0x1C, 0x0E, 0x1C, 0x0E, 0x1C, 0x0E, 0xE3, 0x8E, 0xE3, 0x8E, 0xE3, 0x8E};
const ink_ui_bitmap_t ink_kit_icon_wifi_15 = {.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_wifi_15_data};
static const uint8_t  s_icon_wifi_20_data[60] = {0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0xF0,
                                                 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0,
                                                 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0x0F, 0x00, 0xF0, 0x0F, 0x00, 0xF0, 0x0F, 0x00, 0xF0,
                                                 0x0F, 0x00, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0, 0xF0};
const ink_ui_bitmap_t ink_kit_icon_wifi_20 = {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_icon_wifi_20_data};
static const uint8_t  s_idle_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xE0, 0x0E, 0xE0, 0x0E,
                                                     0xE0, 0x0E, 0xE0, 0x0E, 0xE0, 0x0E, 0xE0, 0x0E, 0xE0, 0x0E,
                                                     0xE0, 0x0E, 0xE0, 0x0E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t  s_idle_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00,
    0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0,
    0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_idle_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xE0, 0x0E, 0xE0, 0x0E,
                                                     0xE0, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x0E,
                                                     0xE0, 0x0E, 0xE0, 0x0E, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_idle_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00,
    0xF0, 0xF0, 0x00, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00, 0xF0, 0xF0,
    0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_press_a_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x0E, 0xFC, 0x0E,
                                                       0xFC, 0x0E, 0xFC, 0x0E, 0xFC, 0x0E, 0xFC, 0x0E, 0xFC, 0x0E,
                                                       0xFC, 0x0E, 0xFC, 0x0E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_press_a_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00,
    0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF,
    0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_press_a_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xE0, 0x0E, 0xE0, 0x0E,
                                                        0xE0, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFE,
                                                        0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_press_a_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00,
    0xF0, 0xF0, 0x00, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_press_b_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xE0, 0x7E, 0xE0, 0x7E,
                                                       0xE0, 0x7E, 0xE0, 0x7E, 0xE0, 0x7E, 0xE0, 0x7E, 0xE0, 0x7E,
                                                       0xE0, 0x7E, 0xE0, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_press_b_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F,
    0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0,
    0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_press_b_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                        0xFF, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x0E,
                                                        0xE0, 0x0E, 0xE0, 0x0E, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_press_b_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00, 0xF0, 0xF0,
    0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_double_a_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x0E, 0xFC, 0x0E,
                                                        0xFC, 0x0E, 0x00, 0x0E, 0x00, 0x0E, 0x00, 0x0E, 0xFC, 0x0E,
                                                        0xFC, 0x0E, 0xFC, 0x0E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_double_a_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00,
    0xF0, 0xFF, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF,
    0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_double_a_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xE0, 0x0E, 0xE0, 0x0E,
                                                         0xE0, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFC, 0x7E,
                                                         0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_double_a_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00,
    0xF0, 0xF0, 0x00, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x0F, 0xF0, 0xFF,
    0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_double_b_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xE0, 0x7E, 0xE0, 0x7E,
                                                        0xE0, 0x7E, 0xE0, 0x00, 0xE0, 0x00, 0xE0, 0x00, 0xE0, 0x7E,
                                                        0xE0, 0x7E, 0xE0, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_double_b_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F,
    0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x00, 0x00, 0xF0, 0x0F, 0xF0, 0xF0,
    0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_double_b_landscape_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E,
                                                         0xFC, 0x7E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x0E,
                                                         0xE0, 0x0E, 0xE0, 0x0E, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_double_b_landscape_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F,
    0xF0, 0xFF, 0x0F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00, 0xF0, 0xF0,
    0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_hold_short_a_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFF, 0x8E, 0xFF, 0x8E,
                                                            0xFF, 0x8E, 0xFC, 0x0E, 0xFC, 0x0E, 0xFC, 0x0E, 0xFC, 0x0E,
                                                            0xFC, 0x0E, 0xFC, 0x0E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_hold_short_a_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0,
    0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF,
    0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_hold_short_a_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xE0, 0x0E, 0xE0, 0x0E,
                                                             0xE0, 0x0E, 0x1C, 0x00, 0x1C, 0x00, 0x1C, 0x00, 0xFF, 0xFE,
                                                             0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_hold_short_a_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00,
    0xF0, 0xF0, 0x00, 0xF0, 0x0F, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x0F, 0x00, 0x00, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_hold_short_b_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xE3, 0xFE, 0xE3, 0xFE,
                                                            0xE3, 0xFE, 0xE0, 0x7E, 0xE0, 0x7E, 0xE0, 0x7E, 0xE0, 0x7E,
                                                            0xE0, 0x7E, 0xE0, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_hold_short_b_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF,
    0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0,
    0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_hold_short_b_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                             0xFF, 0xFE, 0x1C, 0x00, 0x1C, 0x00, 0x1C, 0x00, 0xE0, 0x0E,
                                                             0xE0, 0x0E, 0xE0, 0x0E, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_hold_short_b_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0x0F, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x0F, 0x00, 0x00, 0xF0, 0x00, 0xF0, 0xF0,
    0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_hold_a_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFF, 0x8E, 0xFF, 0x8E,
                                                      0xFF, 0x8E, 0xFC, 0x0E, 0xFC, 0x0E, 0xFC, 0x0E, 0xFF, 0x8E,
                                                      0xFF, 0x8E, 0xFF, 0x8E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_hold_a_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0,
    0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0x00, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF,
    0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_hold_a_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xE0, 0x0E, 0xE0, 0x0E,
                                                       0xE0, 0x0E, 0x1C, 0x70, 0x1C, 0x70, 0x1C, 0x70, 0xFF, 0xFE,
                                                       0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_hold_a_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00,
    0xF0, 0xF0, 0x00, 0xF0, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_hold_b_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xE3, 0xFE, 0xE3, 0xFE,
                                                      0xE3, 0xFE, 0xE0, 0x7E, 0xE0, 0x7E, 0xE0, 0x7E, 0xE3, 0xFE,
                                                      0xE3, 0xFE, 0xE3, 0xFE, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_hold_b_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF,
    0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0x0F, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0,
    0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_hold_b_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                       0xFF, 0xFE, 0x1C, 0x70, 0x1C, 0x70, 0x1C, 0x70, 0xE0, 0x0E,
                                                       0xE0, 0x0E, 0xE0, 0x0E, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_hold_b_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0x0F, 0x0F, 0x00, 0xF0, 0x00, 0xF0, 0xF0,
    0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_hold_long_a_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFF, 0x8E, 0xFF, 0x8E,
                                                           0xFF, 0x8E, 0xFF, 0x8E, 0xFF, 0x8E, 0xFF, 0x8E, 0xFF, 0x8E,
                                                           0xFF, 0x8E, 0xFF, 0x8E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_hold_long_a_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0,
    0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF,
    0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_hold_long_a_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xE0, 0x0E, 0xE0, 0x0E,
                                                            0xE0, 0x0E, 0x1F, 0xF0, 0x1F, 0xF0, 0x1F, 0xF0, 0xFF, 0xFE,
                                                            0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_hold_long_a_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00,
    0xF0, 0xF0, 0x00, 0xF0, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_hold_long_b_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xE3, 0xFE, 0xE3, 0xFE,
                                                           0xE3, 0xFE, 0xE3, 0xFE, 0xE3, 0xFE, 0xE3, 0xFE, 0xE3, 0xFE,
                                                           0xE3, 0xFE, 0xE3, 0xFE, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_hold_long_b_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF,
    0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0,
    0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xF0, 0xFF, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_hold_long_b_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                            0xFF, 0xFE, 0x1F, 0xF0, 0x1F, 0xF0, 0x1F, 0xF0, 0xE0, 0x0E,
                                                            0xE0, 0x0E, 0xE0, 0x0E, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_hold_long_b_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0xF0, 0x00, 0xF0, 0xF0,
    0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xF0, 0x00, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_mod_a_press_b_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E,
                                                             0xFC, 0x7E, 0xFC, 0x00, 0xFC, 0x00, 0xFC, 0x00, 0xFC, 0x7E,
                                                             0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_mod_a_press_b_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F,
    0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x00, 0x00, 0xFF, 0x00, 0x00, 0xFF, 0x00, 0x00, 0xFF, 0x00, 0x00, 0xFF, 0x0F, 0xF0, 0xFF,
    0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_mod_a_press_b_landscape_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E,
                                                              0xFC, 0x7E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFE,
                                                              0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_mod_a_press_b_landscape_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F,
    0xF0, 0xFF, 0x0F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_mod_b_press_a_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E,
                                                             0xFC, 0x7E, 0x00, 0x7E, 0x00, 0x7E, 0x00, 0x7E, 0xFC, 0x7E,
                                                             0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_mod_b_press_a_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F,
    0xF0, 0xFF, 0x0F, 0xF0, 0x00, 0x0F, 0xF0, 0x00, 0x0F, 0xF0, 0x00, 0x0F, 0xF0, 0x00, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF,
    0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_mod_b_press_a_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                              0xFF, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFC, 0x7E,
                                                              0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_mod_b_press_a_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x0F, 0xF0, 0xFF,
    0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_press_ab_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E,
                                                        0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E,
                                                        0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_press_ab_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F,
    0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF,
    0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_press_ab_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                         0xFF, 0xFE, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFE,
                                                         0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_press_ab_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_hold_ab_short_portrait_15_data[30] = {0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E, 0xFF, 0xFE, 0xFF, 0xFE,
                                                             0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                             0xFF, 0xFE, 0xFF, 0xFE, 0xFC, 0x7E, 0xFC, 0x7E, 0xFC, 0x7E};
static const uint8_t s_hold_ab_short_portrait_20_data[60] = {
    0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0, 0xFF, 0x0F, 0xF0};
static const uint8_t s_hold_ab_short_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                              0xFF, 0xFE, 0x1F, 0xF0, 0x1F, 0xF0, 0x1F, 0xF0, 0xFF, 0xFE,
                                                              0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_hold_ab_short_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0x0F, 0xFF, 0x00, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_hold_ab_long_portrait_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                            0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                            0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_hold_ab_long_portrait_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};
static const uint8_t s_hold_ab_long_landscape_15_data[30] = {0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                             0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE,
                                                             0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE, 0xFF, 0xFE};
static const uint8_t s_hold_ab_long_landscape_20_data[60] = {
    0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF,
    0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF,
    0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0, 0xFF, 0xFF, 0xF0};

const ink_ui_bitmap_t ink_kit_gesture_bitmaps[INK_KIT_GESTURE_COUNT][2][2] = {
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_idle_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_idle_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_idle_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_idle_landscape_20_data}}         }, /* idle */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_a_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_a_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_a_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_a_landscape_20_data}}      }, /* press_a */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_b_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_b_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_b_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_b_landscape_20_data}}      }, /* press_b */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_double_a_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_double_a_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_double_a_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_double_a_landscape_20_data}}     }, /* double_a */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_double_b_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_double_b_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_double_b_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_double_b_landscape_20_data}}     }, /* double_b */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_short_a_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_short_a_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_short_a_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_short_a_landscape_20_data}} }, /* hold_short_a */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_short_b_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_short_b_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_short_b_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_short_b_landscape_20_data}} }, /* hold_short_b */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_a_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_a_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_a_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_a_landscape_20_data}}       }, /* hold_a */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_b_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_b_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_b_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_b_landscape_20_data}}       }, /* hold_b */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_long_a_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_long_a_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_long_a_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_long_a_landscape_20_data}}  }, /* hold_long_a */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_long_b_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_long_b_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_long_b_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_long_b_landscape_20_data}}  }, /* hold_long_b */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_mod_a_press_b_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_mod_a_press_b_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_mod_a_press_b_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_mod_a_press_b_landscape_20_data}}}, /* mod_a_press_b */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_mod_b_press_a_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_mod_b_press_a_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_mod_b_press_a_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_mod_b_press_a_landscape_20_data}}}, /* mod_b_press_a */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_ab_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_ab_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_ab_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_press_ab_landscape_20_data}}     }, /* press_ab */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_ab_short_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_ab_short_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_ab_short_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_ab_short_landscape_20_data}}}, /* hold_ab_short */
    {{{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_ab_long_portrait_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_ab_long_portrait_20_data}},
     {{.width = 15, .height = 15, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_ab_long_landscape_15_data},
      {.width = 20, .height = 20, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_hold_ab_long_landscape_20_data}} }, /* hold_ab_long */
};

/* ---- Components ---- */

static const ink_ui_text_style_t s_sans_12_end           = {.font = &ink_ui_font_sans_12, .align = INK_UI_ALIGN_END, .max_lines = 0};
static const ink_ui_text_style_t s_sans_12_start         = {.font = &ink_ui_font_sans_12, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_14_bold_start    = {.font = &ink_ui_font_sans_14_bold, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_14_end           = {.font = &ink_ui_font_sans_14, .align = INK_UI_ALIGN_END, .max_lines = 0};
static const ink_ui_text_style_t s_sans_14_start         = {.font = &ink_ui_font_sans_14, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_16_bold_start    = {.font = &ink_ui_font_sans_16_bold, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_16_bold_start_l2 = {.font = &ink_ui_font_sans_16_bold, .align = INK_UI_ALIGN_START, .max_lines = 2};
static const ink_ui_text_style_t s_sans_16_end           = {.font = &ink_ui_font_sans_16, .align = INK_UI_ALIGN_END, .max_lines = 0};
static const ink_ui_text_style_t s_sans_16_start         = {.font = &ink_ui_font_sans_16, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_20_bold_start    = {.font = &ink_ui_font_sans_20_bold, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_20_bold_start_l2 = {.font = &ink_ui_font_sans_20_bold, .align = INK_UI_ALIGN_START, .max_lines = 2};
static const ink_ui_text_style_t s_sans_20_start         = {.font = &ink_ui_font_sans_20, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_serif_16_start_l3     = {.font = &ink_ui_font_serif_16, .align = INK_UI_ALIGN_START, .max_lines = 3};
static const ink_ui_text_style_t s_serif_28_start        = {.font = &ink_ui_font_serif_28, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_serif_36_start        = {.font = &ink_ui_font_serif_36, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_serif_72_start        = {.font = &ink_ui_font_serif_72, .align = INK_UI_ALIGN_START, .max_lines = 0};

ink_ui_size_t ink_kit_signal(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_signal_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    if (props->level >= 1) { ink_ui_fill(canvas, ink_kit_rect(x0, y0 + 18, x0 + 4, y0 + 22), 0, INK_UI_PAINT_BLACK); }
    if (props->level >= 2) { ink_ui_fill(canvas, ink_kit_rect(x0, y0 + 12, x0 + 4, y0 + 16), 0, INK_UI_PAINT_BLACK); }
    if (props->level >= 3) { ink_ui_fill(canvas, ink_kit_rect(x0, y0 + 6, x0 + 4, y0 + 10), 0, INK_UI_PAINT_BLACK); }
    if (props->level == 4) { ink_ui_fill(canvas, ink_kit_rect(x0, y0, x0 + 4, y0 + 4), 0, INK_UI_PAINT_BLACK); }
    return (ink_ui_size_t){.width = rect.width, .height = 22};
}

ink_ui_size_t ink_kit_battery(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_battery_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    if (props->level >= 1) { ink_ui_fill(canvas, ink_kit_rect(x0, y0, x0 + 4, y0 + 4), 0, INK_UI_PAINT_BLACK); }
    if (props->level >= 2) { ink_ui_fill(canvas, ink_kit_rect(x0 + 6, y0, x0 + 10, y0 + 4), 0, INK_UI_PAINT_BLACK); }
    if (props->level >= 3) { ink_ui_fill(canvas, ink_kit_rect(x0 + 12, y0, x0 + 16, y0 + 4), 0, INK_UI_PAINT_BLACK); }
    if (props->level >= 4) { ink_ui_fill(canvas, ink_kit_rect(x0 + 18, y0, x0 + 22, y0 + 4), 0, INK_UI_PAINT_BLACK); }
    if (props->level == 5) { ink_ui_fill(canvas, ink_kit_rect(x0 + 24, y0, x0 + 28, y0 + 4), 0, INK_UI_PAINT_BLACK); }
    return (ink_ui_size_t){.width = rect.width, .height = 4};
}

ink_ui_size_t ink_kit_status_icon(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_status_icon_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    ink_kit_signal(canvas, ink_kit_rect(x0, y0, x0 + 4, y0 + 22), &props->signal);
    ink_kit_battery(canvas, ink_kit_rect(x0, y0 + 24, x0 + 28, y0 + 28), &props->battery);
    ink_ui_bitmap(canvas, x0 + 7, y0 + 1, props->icon, INK_UI_PAINT_BLACK);
    return (ink_ui_size_t){.width = rect.width, .height = 28};
}

ink_ui_size_t ink_kit_hint(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_hint_t *props) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    const int           cx1    = bounds.width;
    const int           x0     = rect.x;
    const int           y0     = rect.y;
    ink_kit_gesture_draw(canvas, x0, y0 + 9, 15, props->gesture);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 24, y0, cx1, y0 + 27), props->label, &s_sans_16_start, INK_UI_PAINT_BLACK);
    return (ink_ui_size_t){.width = rect.width, .height = 27};
}

ink_ui_size_t ink_kit_header(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_header_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    if (props->tone == INK_KIT_HEADER_TONE_STRONG) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 9, x1 - 80, y0 + 32), props->title, &s_sans_14_bold_start, INK_UI_PAINT_BLACK);
    }
    if (props->tone == INK_KIT_HEADER_TONE_PLAIN) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 10, x1 - 80, y0 + 32), props->title, &s_sans_14_start, INK_UI_PAINT_BLACK);
    }
    ink_ui_text_draw(canvas, ink_kit_rect(x1 - 76, y0 + 10, x1 - 16, y0 + 32), props->side, &s_sans_14_end, INK_UI_PAINT_BLACK);
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 39, x1 - 16, y0 + 40), 0, INK_UI_PAINT_BLACK);
    return (ink_ui_size_t){.width = rect.width, .height = 40};
}

ink_ui_size_t ink_kit_list_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_list_row_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 6, x1 - 72, y0 + 33), props->label, &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x1 - 64, y0 + 6, x1, y0 + 33), props->value, &s_sans_16_end, INK_UI_PAINT_BLACK);
    if (props->state != INK_KIT_LIST_ROW_STATE_IDLE) { ink_ui_fill(canvas, ink_kit_rect(x0, y0 + 38, x1, y0 + 41), 0, INK_UI_PAINT_BLACK); }
    if (props->state == INK_KIT_LIST_ROW_STATE_EDIT_LONG) {
        ink_kit_gesture_draw(canvas, x1 - 110, y0 + 15, 15, INK_KIT_GESTURE_PRESS_A);
        ink_kit_gesture_draw(canvas, x1 - 87, y0 + 15, 15, INK_KIT_GESTURE_PRESS_B);
    }
    if (props->state == INK_KIT_LIST_ROW_STATE_EDIT_SHORT) {
        ink_kit_gesture_draw(canvas, x1 - 86, y0 + 15, 15, INK_KIT_GESTURE_PRESS_A);
        ink_kit_gesture_draw(canvas, x1 - 63, y0 + 15, 15, INK_KIT_GESTURE_PRESS_B);
    }
    if (props->state == INK_KIT_LIST_ROW_STATE_EDIT_SHORT || props->state == INK_KIT_LIST_ROW_STATE_EDIT_LONG) {
        ink_kit_segment_edit(canvas, ink_kit_rect(x0, y0 + 41, x1, y0 + 45), &props->steps);
    }
    return (ink_ui_size_t){.width = rect.width, .height = 48};
}

ink_ui_size_t ink_kit_menu_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_menu_row_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    ink_ui_bitmap(canvas, x0, y0 + 15, props->icon, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 26, y0 + 6, x1, y0 + 33), props->label, &s_sans_16_start, INK_UI_PAINT_BLACK);
    if (props->state == INK_KIT_MENU_ROW_STATE_FOCUS) {
        ink_ui_fill(canvas, ink_kit_rect(x0, y0 + 38, x1, y0 + 41), 0, INK_UI_PAINT_BLACK);
    }
    return (ink_ui_size_t){.width = rect.width, .height = 48};
}

ink_ui_size_t ink_kit_gesture_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_gesture_row_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 6, x1 - 134, y0 + 33), props->label, &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_kit_gesture_draw(canvas, x1 - 15, y0 + 15, 15, props->gesture);
    if (props->state != INK_KIT_GESTURE_ROW_STATE_IDLE) {
        ink_ui_fill(canvas, ink_kit_rect(x0, y0 + 38, x1, y0 + 41), 0, INK_UI_PAINT_BLACK);
    }
    if (props->state == INK_KIT_GESTURE_ROW_STATE_CAPTURE) {
        ink_ui_text_draw(canvas, ink_kit_rect(x1 - 130, y0 + 11, x1 - 24, y0 + 31), "Làm gesture mới", &s_sans_12_end, INK_UI_PAINT_BLACK);
    }
    return (ink_ui_size_t){.width = rect.width, .height = 48};
}

ink_ui_size_t ink_kit_info_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_info_row_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    ink_ui_text_draw(canvas, ink_kit_rect(x0, y0, x1 - 100, y0 + 27), props->label, &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x1 - 96, y0, x1, y0 + 27), props->value, &s_sans_16_end, INK_UI_PAINT_BLACK);
    return (ink_ui_size_t){.width = rect.width, .height = 26};
}

ink_ui_size_t ink_kit_help_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_help_row_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    ink_kit_gesture_draw(canvas, x0, y0 + 9, 15, props->gesture);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 26, y0, x1 - 57, y0 + 27), props->label, &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x1 - 64, y0 + 6, x1, y0 + 26), props->side, &s_sans_12_end, INK_UI_PAINT_BLACK);
    return (ink_ui_size_t){.width = rect.width, .height = 36};
}

ink_ui_size_t ink_kit_stat(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_stat_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    ink_ui_text_draw(canvas, ink_kit_rect(x0, y0, x0 + 64, y0 + 32), props->value, &s_sans_20_bold_start, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 28, x0 + 64, y0 + 48), props->label, &s_sans_12_start, INK_UI_PAINT_BLACK);
    return (ink_ui_size_t){.width = rect.width, .height = 48};
}

ink_ui_size_t ink_kit_stat_hero(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_stat_hero_t *props) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    const int           cx1    = bounds.width;
    const int           x0     = rect.x;
    const int           y0     = rect.y;
    {
        int at0 = x0;
        at0 +=
            ink_ui_text_draw(canvas, ink_kit_rect(at0, y0, cx1, y0 + 52), props->value, &s_serif_72_start, INK_UI_PAINT_BLACK).width + 12;
        {
            int at1 = y0 + 25;
            ink_ui_text_draw(canvas, ink_kit_rect(at0, at1, cx1, at1 + 33), props->label, &s_sans_20_start, INK_UI_PAINT_BLACK);
        }
    }
    return (ink_ui_size_t){.width = rect.width, .height = 58};
}

ink_ui_size_t ink_kit_system_bar(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_system_bar_t *props) {
    const ink_ui_rect_t bounds    = ink_ui_canvas_bounds(canvas);
    const bool          landscape = bounds.width > bounds.height;
    const int           x0        = rect.x;
    const int           y0        = rect.y;
    const int           x1        = rect.x + rect.width;
    const int           y1        = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    if (landscape) {
        ink_ui_fill(canvas, ink_kit_rect(x0, y0, x0 + 1, y0 + 240), 0, INK_UI_PAINT_BLACK);
        ink_kit_gesture_draw(canvas, x0 + 7, y0 + 172, 20, props->gesture);
        ink_kit_status_icon(canvas, ink_kit_rect(x0 + 3, y0 + 204, x0 + 31, y0 + 232), &props->status);
    }
    if (landscape && props->left == INK_KIT_SYSTEM_BAR_LEFT_NOTICE) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 3, y0 + 12, x0 + 33, y0 + 72), props->text, &s_sans_12_start, INK_UI_PAINT_BLACK);
    }
    if (landscape && props->left == INK_KIT_SYSTEM_BAR_LEFT_HINT) {
        ink_kit_gesture_draw(canvas, x0 + 9, y0 + 12, 15, props->hint_gesture);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 3, y0 + 30, x0 + 33, y0 + 50), props->text, &s_sans_12_start, INK_UI_PAINT_BLACK);
    }
    if (!landscape) {
        ink_ui_fill(canvas, ink_kit_rect(x0, y0, x0 + 240, y0 + 1), 0, INK_UI_PAINT_BLACK);
        ink_kit_gesture_draw(canvas, x0 + 172, y0 + 7, 20, props->gesture);
        ink_kit_status_icon(canvas, ink_kit_rect(x0 + 204, y0 + 3, x0 + 232, y0 + 31), &props->status);
    }
    if (!landscape && props->left == INK_KIT_SYSTEM_BAR_LEFT_NOTICE) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 12, y0 + 4, x0 + 164, y0 + 26), props->text, &s_sans_14_start, INK_UI_PAINT_BLACK);
    }
    if (!landscape && props->left == INK_KIT_SYSTEM_BAR_LEFT_HINT) {
        ink_kit_gesture_draw(canvas, x0 + 12, y0 + 9, 15, props->hint_gesture);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 34, y0 + 4, x0 + 164, y0 + 26), props->text, &s_sans_14_start, INK_UI_PAINT_BLACK);
    }
    if (!landscape) { return (ink_ui_size_t){.width = rect.width, .height = 33}; }
    return (ink_ui_size_t){.width = rect.width, .height = 240};
}

ink_ui_size_t ink_kit_rating_cell(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_rating_cell_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    ink_kit_gesture_draw(canvas, x0, y0 + 8, 15, props->gesture);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 21, y0, x0 + 55, y0 + 26), props->label, &s_sans_16_bold_start, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 50, y0 + 5, x0 + 96, y0 + 25), props->interval, &s_sans_12_end, INK_UI_PAINT_BLACK);
    return (ink_ui_size_t){.width = rect.width, .height = 32};
}

ink_ui_size_t ink_kit_rating_grid(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_rating_grid_t *props) {
    const ink_ui_rect_t bounds    = ink_ui_canvas_bounds(canvas);
    const bool          landscape = bounds.width > bounds.height;
    const int           x0        = rect.x;
    const int           y0        = rect.y;
    if (landscape) {
        ink_ui_fill(canvas, ink_kit_rect(x0, y0, x0 + 1, y0 + 176), 0, INK_UI_PAINT_BLACK);
        ink_kit_rating_cell(canvas, ink_kit_rect(x0 + 8, y0 + 120, x0 + 104, y0 + 152), &props->again);
        ink_kit_rating_cell(canvas, ink_kit_rect(x0 + 8, y0 + 56, x0 + 104, y0 + 88), &props->good);
        ink_kit_rating_cell(canvas, ink_kit_rect(x0 + 8, y0 + 88, x0 + 104, y0 + 120), &props->hard);
        ink_kit_rating_cell(canvas, ink_kit_rect(x0 + 8, y0 + 24, x0 + 104, y0 + 56), &props->easy);
    }
    if (!landscape) {
        ink_ui_fill(canvas, ink_kit_rect(x0, y0, x0 + 208, y0 + 1), 0, INK_UI_PAINT_BLACK);
        ink_kit_rating_cell(canvas, ink_kit_rect(x0, y0 + 2, x0 + 96, y0 + 34), &props->again);
        ink_kit_rating_cell(canvas, ink_kit_rect(x0 + 112, y0 + 2, x0 + 208, y0 + 34), &props->good);
        ink_kit_rating_cell(canvas, ink_kit_rect(x0, y0 + 34, x0 + 96, y0 + 66), &props->hard);
        ink_kit_rating_cell(canvas, ink_kit_rect(x0 + 112, y0 + 34, x0 + 208, y0 + 66), &props->easy);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 104, y0 + 6, x0 + 105, y0 + 64), 0, INK_UI_PAINT_BLACK);
    }
    if (!landscape) { return (ink_ui_size_t){.width = rect.width, .height = 66}; }
    return (ink_ui_size_t){.width = rect.width, .height = 176};
}

ink_ui_size_t ink_kit_message(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_message_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    ink_ui_text_draw(canvas, ink_kit_rect(x0, y0, x0 + 208, y0 + 32), props->title, &s_sans_20_bold_start, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 36, x0 + 208, y0 + 90), props->body, &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_kit_hint(canvas, ink_kit_rect(x0, y0 + 102, x0 + 75, y0 + 129), &props->hint);
    return (ink_ui_size_t){.width = rect.width, .height = 132};
}

ink_ui_size_t ink_kit_home_slot_count(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_home_slot_count_t *props) {
    const ink_ui_rect_t bounds    = ink_ui_canvas_bounds(canvas);
    const bool          landscape = bounds.width > bounds.height;
    const int           x0        = rect.x;
    const int           y0        = rect.y;
    const int           x1        = rect.x + rect.width;
    const int           y1        = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    if (landscape) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 12, x0 + 176, y0 + 34), props->title, &s_sans_14_start, INK_UI_PAINT_BLACK);
    }
    if (!landscape) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 12, x0 + 224, y0 + 34), props->title, &s_sans_14_start, INK_UI_PAINT_BLACK);
    }
    ink_kit_stat_hero(canvas, ink_kit_rect(x0 + 14, y0 + 53, x0 + 138, y0 + 111), &props->count);
    if (landscape) { ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 124, x0 + 176, y0 + 125), 0, INK_UI_PAINT_BLACK); }
    if (landscape && props->numbers == INK_KIT_HOME_SLOT_COUNT_NUMBERS_WIDE) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 128, x0 + 126, y0 + 155), props->name_1, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 128, y0 + 128, x0 + 176, y0 + 155), props->num_1, &s_sans_16_end, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 154, x0 + 126, y0 + 181), props->name_2, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 128, y0 + 154, x0 + 176, y0 + 181), props->num_2, &s_sans_16_end, INK_UI_PAINT_BLACK);
    }
    if (landscape && props->numbers == INK_KIT_HOME_SLOT_COUNT_NUMBERS_NARROW) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 128, x0 + 144, y0 + 155), props->name_1, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 146, y0 + 128, x0 + 176, y0 + 155), props->num_1, &s_sans_16_end, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 154, x0 + 144, y0 + 181), props->name_2, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 146, y0 + 154, x0 + 176, y0 + 181), props->num_2, &s_sans_16_end, INK_UI_PAINT_BLACK);
    }
    if (landscape) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 186, x0 + 176, y0 + 206), props->last, &s_sans_12_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 191, y0, x0 + 192, y0 + 240), 0, INK_UI_PAINT_BLACK);
    }
    if (!landscape) { ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 124, x0 + 224, y0 + 125), 0, INK_UI_PAINT_BLACK); }
    if (!landscape && props->numbers == INK_KIT_HOME_SLOT_COUNT_NUMBERS_WIDE) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 128, x0 + 174, y0 + 155), props->name_1, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 176, y0 + 128, x0 + 224, y0 + 155), props->num_1, &s_sans_16_end, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 154, x0 + 174, y0 + 181), props->name_2, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 176, y0 + 154, x0 + 224, y0 + 181), props->num_2, &s_sans_16_end, INK_UI_PAINT_BLACK);
    }
    if (!landscape && props->numbers == INK_KIT_HOME_SLOT_COUNT_NUMBERS_NARROW) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 128, x0 + 192, y0 + 155), props->name_1, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 194, y0 + 128, x0 + 224, y0 + 155), props->num_1, &s_sans_16_end, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 154, x0 + 192, y0 + 181), props->name_2, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 194, y0 + 154, x0 + 224, y0 + 181), props->num_2, &s_sans_16_end, INK_UI_PAINT_BLACK);
    }
    if (!landscape) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 186, x0 + 224, y0 + 206), props->last, &s_sans_12_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 222, x0 + 224, y0 + 223), 0, INK_UI_PAINT_BLACK);
    }
    if (!landscape) { return (ink_ui_size_t){.width = rect.width, .height = 223}; }
    return (ink_ui_size_t){.width = rect.width, .height = 240};
}

ink_ui_size_t ink_kit_home_slot_message(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_home_slot_message_t *props) {
    const ink_ui_rect_t bounds    = ink_ui_canvas_bounds(canvas);
    const bool          landscape = bounds.width > bounds.height;
    const int           x0        = rect.x;
    const int           y0        = rect.y;
    const int           x1        = rect.x + rect.width;
    const int           y1        = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    if (landscape) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 48, x0 + 176, y0 + 80), props->title, &s_sans_20_bold_start,
                         INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 88, x0 + 176, y0 + 169), props->body, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 191, y0, x0 + 192, y0 + 240), 0, INK_UI_PAINT_BLACK);
    }
    if (!landscape) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 48, x0 + 224, y0 + 80), props->title, &s_sans_20_bold_start,
                         INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 88, x0 + 224, y0 + 142), props->body, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 222, x0 + 224, y0 + 223), 0, INK_UI_PAINT_BLACK);
    }
    if (!landscape) { return (ink_ui_size_t){.width = rect.width, .height = 223}; }
    return (ink_ui_size_t){.width = rect.width, .height = 240};
}

ink_ui_size_t ink_kit_home_slot_word(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_home_slot_word_t *props) {
    const ink_ui_rect_t bounds    = ink_ui_canvas_bounds(canvas);
    const bool          landscape = bounds.width > bounds.height;
    const int           x0        = rect.x;
    const int           y0        = rect.y;
    const int           x1        = rect.x + rect.width;
    const int           y1        = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    if (landscape) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 12, x0 + 176, y0 + 34), props->title, &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 50, x0 + 176, y0 + 91), props->word, &s_serif_28_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 92, x0 + 176, y0 + 114), props->ipa, &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 124, x0 + 176, y0 + 125), 0, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 128, x0 + 176, y0 + 155), props->meaning, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 154, x0 + 176, y0 + 181), props->tomorrow, &s_sans_16_start,
                         INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 186, x0 + 176, y0 + 206), props->last, &s_sans_12_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 191, y0, x0 + 192, y0 + 240), 0, INK_UI_PAINT_BLACK);
    }
    if (!landscape) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 12, x0 + 224, y0 + 34), props->title, &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 50, x0 + 224, y0 + 91), props->word, &s_serif_28_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 92, x0 + 224, y0 + 114), props->ipa, &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 124, x0 + 224, y0 + 125), 0, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 128, x0 + 224, y0 + 155), props->meaning, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 154, x0 + 224, y0 + 181), props->tomorrow, &s_sans_16_start,
                         INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 186, x0 + 224, y0 + 206), props->last, &s_sans_12_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 222, x0 + 224, y0 + 223), 0, INK_UI_PAINT_BLACK);
    }
    if (!landscape) { return (ink_ui_size_t){.width = rect.width, .height = 223}; }
    return (ink_ui_size_t){.width = rect.width, .height = 240};
}

ink_ui_size_t ink_kit_word_title(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_word_title_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    if (props->fit == INK_KIT_WORD_TITLE_FIT_TWO_LINES) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 4, x1, y0 + 86), props->word, &s_serif_28_start, INK_UI_PAINT_BLACK);
    }
    if (props->fit == INK_KIT_WORD_TITLE_FIT_SMALL) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 8, x1, y0 + 49), props->word, &s_serif_28_start, INK_UI_PAINT_BLACK);
    }
    if (props->fit == INK_KIT_WORD_TITLE_FIT_LARGE) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0, x1, y0 + 51), props->word, &s_serif_36_start, INK_UI_PAINT_BLACK);
    }
    if (props->fit == INK_KIT_WORD_TITLE_FIT_TWO_LINES) { return (ink_ui_size_t){.width = rect.width, .height = 86}; }
    return (ink_ui_size_t){.width = rect.width, .height = 51};
}

ink_ui_size_t ink_kit_word_head(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_word_head_t *props) {
    const ink_ui_rect_t bounds    = ink_ui_canvas_bounds(canvas);
    const bool          landscape = bounds.width > bounds.height;
    const int           x0        = rect.x;
    const int           y0        = rect.y;
    const int           x1        = rect.x + rect.width;
    if (props->fit == INK_KIT_WORD_HEAD_FIT_TWO_LINES) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 4, x1, y0 + 86), props->word, &s_serif_28_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 84, x1, y0 + 106), props->ipa, &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0, y0 + 112, x1, y0 + 113), 0, INK_UI_PAINT_BLACK);
    }
    if (props->fit == INK_KIT_WORD_HEAD_FIT_SMALL) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 8, x1, y0 + 49), props->word, &s_serif_28_start, INK_UI_PAINT_BLACK);
    }
    if (props->fit == INK_KIT_WORD_HEAD_FIT_LARGE) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0, x1, y0 + 51), props->word, &s_serif_36_start, INK_UI_PAINT_BLACK);
    }
    if (landscape && props->fit != INK_KIT_WORD_HEAD_FIT_TWO_LINES) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 46, x1, y0 + 68), props->ipa, &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0, y0 + 74, x1, y0 + 75), 0, INK_UI_PAINT_BLACK);
    }
    if (!landscape && props->fit != INK_KIT_WORD_HEAD_FIT_TWO_LINES) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0 + 50, x1, y0 + 72), props->ipa, &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0, y0 + 82, x1, y0 + 83), 0, INK_UI_PAINT_BLACK);
    }
    if (!landscape && props->fit != INK_KIT_WORD_HEAD_FIT_TWO_LINES) { return (ink_ui_size_t){.width = rect.width, .height = 83}; }
    if (props->fit == INK_KIT_WORD_HEAD_FIT_TWO_LINES) { return (ink_ui_size_t){.width = rect.width, .height = 113}; }
    return (ink_ui_size_t){.width = rect.width, .height = 75};
}

ink_ui_size_t ink_kit_card_answer(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_card_answer_t *props) {
    const ink_ui_rect_t bounds    = ink_ui_canvas_bounds(canvas);
    const bool          landscape = bounds.width > bounds.height;
    const int           x0        = rect.x;
    const int           y0        = rect.y;
    const int           x1        = rect.x + rect.width;
    const int           y1        = rect.y + rect.height;
    if (landscape && props->size == INK_KIT_CARD_ANSWER_SIZE_LARGE) {
        {
            int at0 = y0 + 2;
            at0 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at0, x1, y1), props->meaning, &s_sans_20_bold_start_l2, INK_UI_PAINT_BLACK)
                       .height;
            {
                int at1 = at0 + 1;
                at1 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->example, &s_serif_16_start_l3, INK_UI_PAINT_BLACK)
                           .height;
                at0 = at1 + 0;
            }
            {
                int at1 = at0 + 6;
                /* Left out as a whole when it does not fit. */
                if (ink_ui_text_measure(canvas, props->note, x1 - (x0), &s_sans_20_start).height <= y1 - (at1)) {
                    ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->note, &s_sans_20_start, INK_UI_PAINT_BLACK);
                }
            }
        }
    }
    if (landscape && props->size == INK_KIT_CARD_ANSWER_SIZE_MEDIUM) {
        {
            int at0 = y0 + 2;
            at0 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at0, x1, y1), props->meaning, &s_sans_20_bold_start_l2, INK_UI_PAINT_BLACK)
                       .height;
            {
                int at1 = at0 + 1;
                at1 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->example, &s_serif_16_start_l3, INK_UI_PAINT_BLACK)
                           .height;
                at0 = at1 + 0;
            }
            {
                int at1 = at0 + 6;
                /* Left out as a whole when it does not fit. */
                if (ink_ui_text_measure(canvas, props->note, x1 - (x0), &s_sans_16_start).height <= y1 - (at1)) {
                    ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->note, &s_sans_16_start, INK_UI_PAINT_BLACK);
                }
            }
        }
    }
    if (landscape && props->size == INK_KIT_CARD_ANSWER_SIZE_SMALL) {
        {
            int at0 = y0 + 2;
            at0 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at0, x1, y1), props->meaning, &s_sans_16_bold_start_l2, INK_UI_PAINT_BLACK)
                       .height;
            {
                int at1 = at0 + 1;
                at1 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->example, &s_serif_16_start_l3, INK_UI_PAINT_BLACK)
                           .height;
                at0 = at1 + 0;
            }
            {
                int at1 = at0 + 6;
                /* Left out as a whole when it does not fit. */
                if (ink_ui_text_measure(canvas, props->note, x1 - (x0), &s_sans_14_start).height <= y1 - (at1)) {
                    ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->note, &s_sans_14_start, INK_UI_PAINT_BLACK);
                }
            }
        }
    }
    if (!landscape && props->size == INK_KIT_CARD_ANSWER_SIZE_LARGE) {
        {
            int at0 = y0 + 4;
            at0 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at0, x1, y1), props->meaning, &s_sans_20_bold_start_l2, INK_UI_PAINT_BLACK)
                       .height;
            {
                int at1 = at0 + 8;
                at1 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->example, &s_serif_16_start_l3, INK_UI_PAINT_BLACK)
                           .height;
                at0 = at1 + 0;
            }
            {
                int at1 = at0 + 9;
                /* Left out as a whole when it does not fit. */
                if (ink_ui_text_measure(canvas, props->note, x1 - (x0), &s_sans_20_start).height <= y1 - (at1)) {
                    ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->note, &s_sans_20_start, INK_UI_PAINT_BLACK);
                }
            }
        }
    }
    if (!landscape && props->size == INK_KIT_CARD_ANSWER_SIZE_MEDIUM) {
        {
            int at0 = y0 + 4;
            at0 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at0, x1, y1), props->meaning, &s_sans_20_bold_start_l2, INK_UI_PAINT_BLACK)
                       .height;
            {
                int at1 = at0 + 8;
                at1 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->example, &s_serif_16_start_l3, INK_UI_PAINT_BLACK)
                           .height;
                at0 = at1 + 0;
            }
            {
                int at1 = at0 + 9;
                /* Left out as a whole when it does not fit. */
                if (ink_ui_text_measure(canvas, props->note, x1 - (x0), &s_sans_16_start).height <= y1 - (at1)) {
                    ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->note, &s_sans_16_start, INK_UI_PAINT_BLACK);
                }
            }
        }
    }
    if (!landscape && props->size == INK_KIT_CARD_ANSWER_SIZE_SMALL) {
        {
            int at0 = y0 + 4;
            at0 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at0, x1, y1), props->meaning, &s_sans_16_bold_start_l2, INK_UI_PAINT_BLACK)
                       .height;
            {
                int at1 = at0 + 8;
                at1 += ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->example, &s_serif_16_start_l3, INK_UI_PAINT_BLACK)
                           .height;
                at0 = at1 + 0;
            }
            {
                int at1 = at0 + 9;
                /* Left out as a whole when it does not fit. */
                if (ink_ui_text_measure(canvas, props->note, x1 - (x0), &s_sans_14_start).height <= y1 - (at1)) {
                    ink_ui_text_draw(canvas, ink_kit_rect(x0, at1, x1, y1), props->note, &s_sans_14_start, INK_UI_PAINT_BLACK);
                }
            }
        }
    }
    if (!landscape) { return (ink_ui_size_t){.width = rect.width, .height = 182}; }
    return (ink_ui_size_t){.width = rect.width, .height = 117};
}

ink_ui_size_t ink_kit_card_text(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_card_text_t *props) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    if (props->size == INK_KIT_CARD_TEXT_SIZE_LARGE) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0, x1, y1), props->text, &s_sans_20_start, INK_UI_PAINT_BLACK);
    }
    if (props->size == INK_KIT_CARD_TEXT_SIZE_MEDIUM) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0, x1, y1), props->text, &s_sans_16_start, INK_UI_PAINT_BLACK);
    }
    if (props->size == INK_KIT_CARD_TEXT_SIZE_SMALL) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0, y0, x1, y1), props->text, &s_sans_14_start, INK_UI_PAINT_BLACK);
    }
    return (ink_ui_size_t){.width = rect.width, .height = 151};
}
