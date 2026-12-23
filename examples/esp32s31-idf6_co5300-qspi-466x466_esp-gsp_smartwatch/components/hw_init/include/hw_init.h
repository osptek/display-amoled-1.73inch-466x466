/*
 * SPDX-FileCopyrightText: 2026 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: LicenseRef-Espressif-Modified-MIT
 */

/* Board bring-up for the ESP32-S31 osptek 1.73" 466x466 AMOLED:
 * CO5300 QSPI panel with TE and CST820 I2C touch. */

#pragma once

#include "esp_err.h"
#include "esp_display_present_config.h"
#include "esp_lcd_touch.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HW_LCD_H_RES             466
#define HW_LCD_V_RES             466
#define HW_LCD_X_GAP             6
#define HW_LCD_Y_GAP             0
#define HW_LCD_TE_GPIO           34
#define HW_LCD_BUS_FREQ_HZ       (50 * 1000 * 1000)
#define HW_LCD_BUS_DATA_LINES    4

/**
 * Brings the CO5300 panel up and returns its complete present target.
 * Interface type, byte order and TE wiring remain in this hardware
 * layer; applications do not select anti-tearing modes.
 */
esp_err_t hw_lcd_init(
    esp_display_present_target_config_t *out_target_config);

/**
 * Brings the CST820 touch controller up. Returns ESP_ERR_NOT_FOUND
 * when the controller does not respond (run without touch).
 */
esp_err_t hw_touch_init(esp_lcd_touch_handle_t *out_touch);

#ifdef __cplusplus
}
#endif
