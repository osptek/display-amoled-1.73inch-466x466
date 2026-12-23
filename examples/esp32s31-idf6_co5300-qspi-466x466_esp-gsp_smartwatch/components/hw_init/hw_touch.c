/*
 * SPDX-FileCopyrightText: 2026 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: LicenseRef-Espressif-Modified-MIT
 */

#include "hw_init.h"

#include "driver/i2c_master.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_lcd_touch_cst820.h"

static const char *TAG = "hw_touch";

#define TOUCH_I2C_SPEED_HZ 400000
#define PIN_NUM_TOUCH_SDA  11
#define PIN_NUM_TOUCH_SCL  9
#define PIN_NUM_TOUCH_RST  13
#define PIN_NUM_TOUCH_INT  15
#define TOUCH_NAME         "CST820"

esp_err_t hw_touch_init(esp_lcd_touch_handle_t *out_touch)
{
    ESP_LOGI(TAG, "Initializing touch controller (%s)", TOUCH_NAME);
    i2c_master_bus_handle_t bus;
    i2c_master_bus_config_t bus_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .sda_io_num = PIN_NUM_TOUCH_SDA,
        .scl_io_num = PIN_NUM_TOUCH_SCL,
        .i2c_port = I2C_NUM_0,
        .glitch_ignore_cnt = 7,
    };
    bus_config.flags.enable_internal_pullup = true;
    ESP_RETURN_ON_ERROR(i2c_new_master_bus(&bus_config, &bus), TAG,
                        "I2C bus");

    esp_lcd_panel_io_i2c_config_t io_config =
        ESP_LCD_TOUCH_IO_I2C_CST820_CONFIG();
    io_config.scl_speed_hz = TOUCH_I2C_SPEED_HZ;
    esp_lcd_panel_io_handle_t io;
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_i2c(bus, &io_config, &io),
                        TAG, "touch io");

    esp_lcd_touch_config_t touch_config = {
        .x_max = HW_LCD_H_RES,
        .y_max = HW_LCD_V_RES,
        .rst_gpio_num = PIN_NUM_TOUCH_RST,
        .int_gpio_num = PIN_NUM_TOUCH_INT,
        .levels = {
            .reset = 0,
            .interrupt = 0,
        },
        .flags = {
            .swap_xy = 0,
            .mirror_x = 0,
            .mirror_y = 0,
        },
    };
    esp_err_t ret = esp_lcd_touch_new_i2c_cst820(io, &touch_config,
                    out_touch);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "%s not responding; running without touch",
                 TOUCH_NAME);
        esp_lcd_panel_io_del(io);
        return ESP_ERR_NOT_FOUND;
    }
    return ESP_OK;
}
