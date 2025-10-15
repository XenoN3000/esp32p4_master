#pragma once

#include "Display.h"
#include "driver/i2c_master.h"
#include "esp_lcd_touch_gt911.h"

#include "esp_lcd_mipi_dsi.h"
#include "esp_lvgl_port.h"

constexpr bool SWAP_XY = false;
constexpr bool MIRROR_X = false;
constexpr bool MIRROR_Y = false;

namespace  I2C {
    constexpr gpio_num_t SDA_GPIO = GPIO_NUM_7;
    constexpr gpio_num_t SCL_GPIO = GPIO_NUM_8;

    constexpr i2c_master_bus_config_t i2cBusConfig() {
        i2c_master_bus_config_t config{};
        config.i2c_port = I2C_NUM_1;
        config.sda_io_num = SDA_GPIO;
        config.scl_io_num = SCL_GPIO;
        config.clk_source = I2C_CLK_SRC_DEFAULT;
        config.flags.enable_internal_pullup = true;
        return config;
    }

}

namespace Touch {
    constexpr gpio_num_t TOUCH_RST_GPIO = GPIO_NUM_NC;
    constexpr gpio_num_t TOUCH_INT_GPIO = GPIO_NUM_NC;

    constexpr esp_lcd_panel_io_i2c_config_t i2cPanelIO() {
        esp_lcd_panel_io_i2c_config_t config{};
        config.dev_addr = ESP_LCD_TOUCH_IO_I2C_GT911_ADDRESS;
        config.control_phase_bytes = 1;
        config.dc_bit_offset = 0;
        config.lcd_cmd_bits = 16;
        config.flags.disable_control_phase = 1;
        config.scl_speed_hz = 400000;

        return config;
    }

    constexpr esp_lcd_touch_config_t touchConfig() {
        esp_lcd_touch_config_t config{};
        config.x_max = HRES;
        config.y_max = VRES;
        config.rst_gpio_num = TOUCH_RST_GPIO;
        config.int_gpio_num = TOUCH_INT_GPIO;
        config.levels = {0, 0};
        config.flags = {SWAP_XY, MIRROR_X, MIRROR_Y};
        return config;
    }

}

namespace Display {

    constexpr esp_lcd_dpi_panel_config_t hx8394PanelConfig() {
        esp_lcd_dpi_panel_config_t cfg{};

        cfg.dpi_clk_src = MIPI_DSI_DPI_CLK_SRC_DEFAULT;
        cfg.dpi_clock_freq_mhz = 58;
        cfg.virtual_channel = 0;
        cfg.pixel_format = LCD_COLOR_PIXEL_FORMAT_RGB565;
        cfg.num_fbs = 2;

        cfg.video_timing.h_size = HRES;
        cfg.video_timing.v_size = VRES;

        cfg.video_timing.hsync_back_porch = 20;
        cfg.video_timing.hsync_pulse_width = 20;
        cfg.video_timing.hsync_front_porch = 40;

        cfg.video_timing.vsync_back_porch = 10;
        cfg.video_timing.vsync_pulse_width = 4;
        cfg.video_timing.vsync_front_porch = 24;


        cfg.flags.use_dma2d = true;
        return cfg;
    }

    inline lvgl_port_display_cfg_t displayConfig(const esp_lcd_panel_io_handle_t &lcd_dbi_io, const esp_lcd_panel_handle_t &lcd_display_panel) {
        lvgl_port_display_cfg_t disp_cfg{};
        disp_cfg.io_handle = lcd_dbi_io;
        disp_cfg.panel_handle = lcd_display_panel;
        disp_cfg.control_handle = nullptr;
        disp_cfg.buffer_size = HRES * VRES;
        disp_cfg.double_buffer = true;
        disp_cfg.hres = HRES;
        disp_cfg.vres = VRES;
        disp_cfg.monochrome = false;
        disp_cfg.rotation.swap_xy = SWAP_XY;
        disp_cfg.rotation.mirror_x = MIRROR_X;
        disp_cfg.rotation.mirror_y = MIRROR_Y;

        disp_cfg.color_format = LV_COLOR_FORMAT_RGB565;
        disp_cfg.flags.buff_dma = true;
        disp_cfg.flags.buff_spiram = true;
        disp_cfg.flags.sw_rotate = true;
        return disp_cfg;
    }

}