/*
 * SPDX-FileCopyrightText: 2026 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: LicenseRef-Espressif-Modified-MIT
 */

/* ESP32-S31 osptek 1.73" 466x466 AMOLED (CO5300 QSPI, TE) + CST820.
 * The init sequence ends with TEON so the panel emits tearing-effect
 * pulses for the presenter's TE-synchronized transfers. */

#include "hw_init.h"

#include "driver/spi_master.h"
#include "esp_check.h"
#include "esp_lcd_co5300.h"

static const char *TAG = "hw_lcd";

#define PIN_CO5300_CS        GPIO_NUM_17
#define PIN_CO5300_SCK       GPIO_NUM_8
#define PIN_CO5300_DATA0     GPIO_NUM_10
#define PIN_CO5300_DATA1     GPIO_NUM_12
#define PIN_CO5300_DATA2     GPIO_NUM_14
#define PIN_CO5300_DATA3     GPIO_NUM_16
#define PIN_CO5300_RST       GPIO_NUM_19
#define HW_CO5300_BRIGHTNESS 80

static const co5300_lcd_init_cmd_t co5300_qspi_init[] = {
    //  {cmd, { data }, data_size, delay_ms}
    {0xFE, (uint8_t []){0x00}, 1, 0},
    {0x11, (uint8_t []){0x00}, 0, 120}, // Sleep Out
    {0x35, (uint8_t []){0x00}, 1, 0},   // TE on
    {0xFE, (uint8_t []){0x00}, 1, 0},
    {0xC4, (uint8_t []){0x80}, 1, 0},
    {0x3A, (uint8_t []){0x55}, 1, 0},   // RGB565
    {0x53, (uint8_t []){0x20}, 1, 0},
    {0x63, (uint8_t []){0xFF}, 1, 0},
    {0x2A, (uint8_t []){0x00, 0x00, 0x01, 0xBF}, 4, 0},
    {0x2B, (uint8_t []){0x00, 0x00, 0x01, 0x6F}, 4, 0},
    {0x51, (uint8_t []){0xA0}, 1, 0},   // Brightness
    {0x58, (uint8_t []){0x07}, 1, 10},
};

esp_err_t hw_lcd_init(
    esp_display_present_target_config_t *out_target_config)
{
    spi_bus_config_t bus_config = CO5300_PANEL_BUS_QSPI_CONFIG(
                                      PIN_CO5300_SCK, PIN_CO5300_DATA0,
                                      PIN_CO5300_DATA1, PIN_CO5300_DATA2,
                                      PIN_CO5300_DATA3,
                                      HW_LCD_H_RES * HW_LCD_V_RES * 2);
    ESP_RETURN_ON_ERROR(spi_bus_initialize(SPI2_HOST, &bus_config,
                                           SPI_DMA_CH_AUTO),
                        TAG, "spi bus");

    esp_lcd_panel_io_spi_config_t io_config = {
        .cs_gpio_num = PIN_CO5300_CS,
        .dc_gpio_num = -1,
        .spi_mode = 0,
        .pclk_hz = HW_LCD_BUS_FREQ_HZ,
        .trans_queue_depth = 1,
        .lcd_cmd_bits = 32,
        .lcd_param_bits = 8,
        .flags = {
            .quad_mode = true,
            /* The presenter may place its draw buffers in PSRAM. */
            .psram_dma_direct = true,
        },
    };
    esp_lcd_panel_io_handle_t io;
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_spi(
                            (esp_lcd_spi_bus_handle_t)SPI2_HOST,
                            &io_config, &io),
                        TAG, "panel io");

    co5300_vendor_config_t vendor_config = {
        .init_cmds = co5300_qspi_init,
        .init_cmds_size = sizeof(co5300_qspi_init) /
        sizeof(co5300_qspi_init[0]),
        .flags = {
            .use_qspi_interface = 1,
        },
    };
    esp_lcd_panel_dev_config_t panel_config = {
        .reset_gpio_num = PIN_CO5300_RST,
        /* RGB565 data is sent RGB (red in the high bits); the panel driver
         * sets the MADCTL BGR bit only for LCD_RGB_ELEMENT_ORDER_BGR. */
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .bits_per_pixel = 16,
        .vendor_config = &vendor_config,
    };
    esp_lcd_panel_handle_t panel;
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_co5300(io, &panel_config,
                        &panel),
                        TAG, "panel");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_reset(panel), TAG, "reset");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_init(panel), TAG, "init");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_set_gap(panel, HW_LCD_X_GAP,
                        HW_LCD_Y_GAP),
                        TAG, "gap");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_disp_on_off(panel, true), TAG,
                        "disp on");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_co5300_set_brightness(
                            panel, HW_CO5300_BRIGHTNESS),
                        TAG, "brightness");
    *out_target_config = (esp_display_present_target_config_t) {
        .hw = {
            .panel = panel,
            .io = io,
            .panel_type = ESP_DISPLAY_PRESENT_PANEL_IO,
            .input_pixel_format = ESP_DISPLAY_PRESENT_PIXEL_FORMAT_RGB565,
            .rotation = ESP_DISPLAY_PRESENT_ROTATE_0,
            .swap_bytes = true,
            .te_enabled = true,
            .te_sync = {
                .gpio_num = HW_LCD_TE_GPIO,
                .bus_freq_hz = HW_LCD_BUS_FREQ_HZ,
                .data_lines = HW_LCD_BUS_DATA_LINES,
            },
        },
        .fb = {
            .mode = ESP_DISPLAY_PRESENT_MODE_AUTO,
        },
    };
    return ESP_OK;
}