#include "Display.h"
#include "Configs.h"

#include "esp_log.h"
#include "driver/ledc.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_ldo_regulator.h"

#include "lvgl.h"
#include "ui.h"

#include "esp_check.h"
#include "esp_lcd_hx8394.h"
#include "espressif__i2c_bus/include/i2c_bus.h"
static auto TAG = "Display";

static lv_display_t *display = nullptr;

namespace I2C {
    i2c_master_bus_handle_t lcd_i2c_bus = nullptr;

    void init() {
        // I2C bus config
        constexpr i2c_master_bus_config_t bus_cfg = i2cBusConfig();
        ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &lcd_i2c_bus));
    }
}


namespace Touch {
    lv_indev_t *lv_indev = nullptr;
    esp_lcd_panel_io_handle_t lcd_i2c_io = nullptr;
    esp_lcd_touch_handle_t lcd_tp_handle = nullptr;

    bool init() {
        // GT911 touch config
        constexpr esp_lcd_panel_io_i2c_config_t tp_io_cfg = i2cPanelIO();
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(I2C::lcd_i2c_bus, &tp_io_cfg, &lcd_i2c_io));

        constexpr esp_lcd_touch_config_t tp_cfg = touchConfig();
        ESP_ERROR_CHECK(esp_lcd_touch_new_i2c_gt911(lcd_i2c_io, &tp_cfg, &lcd_tp_handle));

        lvgl_port_touch_cfg_t touch_cfg{};
        touch_cfg.disp = display;
        touch_cfg.handle = lcd_tp_handle;

        lv_indev = lvgl_port_add_touch(&touch_cfg);

        ESP_LOGI(TAG, "Touch initialized (GT911)");
        return true;
    }
}


namespace Display {
    esp_err_t dsiPhyInit() {
        static esp_ldo_channel_handle_t disp_phy_pwr_chan = nullptr;
        esp_ldo_channel_config_t ldo_cfg{};
        ldo_cfg.chan_id = 3;
        ldo_cfg.voltage_mv = 2500;

        ESP_RETURN_ON_ERROR(esp_ldo_acquire_channel(&ldo_cfg, &disp_phy_pwr_chan), TAG,
                            "Acquire LDO channel for DPHY failed");
        ESP_LOGI(TAG, "MIPI DSI PHY Powered on");

        return ESP_OK;
    }

    bool init() {
        lvgl_port_cfg_t lvgl_cfg{};
        lvgl_cfg.task_priority = 4;
        lvgl_cfg.task_stack = 10240;
        lvgl_cfg.task_affinity = -1;
        lvgl_cfg.task_max_sleep_ms = 500;
        lvgl_cfg.timer_period_ms = 5;


        lvgl_port_init(&lvgl_cfg);
        dsiPhyInit();
        I2C::init();


        ESP_LOGI(TAG, "Initialize MIPI DSI bus");
        esp_lcd_dsi_bus_handle_t mipi_dsi_bus = nullptr;
        constexpr esp_lcd_dsi_bus_config_t bus_config = HX8394_PANEL_BUS_DSI_2CH_CONFIG();
        ESP_ERROR_CHECK(esp_lcd_new_dsi_bus(&bus_config, &mipi_dsi_bus));

        ESP_LOGI(TAG, "Install panel IO");
        esp_lcd_panel_io_handle_t mipi_dbi_io = nullptr;
        constexpr esp_lcd_dbi_io_config_t dbi_config = HX8394_PANEL_IO_DBI_CONFIG();
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_dbi(mipi_dsi_bus, &dbi_config, &mipi_dbi_io));

        ESP_LOGI(TAG, "Install HX8394 panel driver");
        constexpr esp_lcd_dpi_panel_config_t dpi_config = hx8394PanelConfig();

        hx8394_vendor_config_t vendor_cfg{};
        vendor_cfg.mipi_config.dsi_bus = mipi_dsi_bus;
        vendor_cfg.mipi_config.dpi_config = &dpi_config;
        vendor_cfg.mipi_config.lane_num = 2;

        esp_lcd_panel_dev_config_t panel_cfg{};
        panel_cfg.reset_gpio_num = GPIO_NUM_NC;
        panel_cfg.rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB;
        panel_cfg.bits_per_pixel = 16;
        panel_cfg.vendor_config = &vendor_cfg;

        esp_lcd_panel_handle_t panel_handle = nullptr;
        ESP_ERROR_CHECK(esp_lcd_new_panel_hx8394(mipi_dbi_io, &panel_cfg, &panel_handle));
        ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_handle));
        ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle));
        ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel_handle, true));

        // 4. LVGL binding
        const lvgl_port_display_cfg_t disp_cfg = displayConfig(mipi_dbi_io, panel_handle);
        constexpr lvgl_port_display_dsi_cfg_t dsi_cfg = {
            .flags = {
                .avoid_tearing = false,
            }
        };

        display = lvgl_port_add_disp_dsi(&disp_cfg, &dsi_cfg);
        lv_disp_set_rotation(display, LV_DISPLAY_ROTATION_90);

        ESP_LOGI(TAG, "Display initialized %dx%d", HRES, VRES);
        Touch::init();

        return true;
    }


    [[noreturn]]
    void taskHandler([[maybe_unused]] void *pvParameter) {
        init();
        ui_init();



        while (true) {
            if (lvgl_port_lock(0)) {
                ui_tick();
                lvgl_port_unlock();
            }
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }
}
