//
// Created by hosein nahari on 10/13/25.
//

#include "main.hpp"
#include "ITask.hpp"
#include "ModbusDriver.hpp"
#include "WifiDriver.hpp"
#include "Display.h"
using namespace modbusdriver;
using namespace wifidriver;
#ifdef __cplusplus
extern "C" {
#endif

mb_parameter_descriptor_t param[] = {Default_Parameter_Descriptor()};

void app_main(void) {

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    ESP_ERROR_CHECK(ret);

    auto modbus = ModbusDriver::New_CreateModBus(param, 1, Default_UIC(), Default_Comm());
    auto wifi = WifiDriver::CreateWiFiDriver(CONFIG_ESP_WIFI_SSID,CONFIG_ESP_WIFI_PASSWORD);


    wifi.init();
    modbus->startTask("MODBUS-MASTER", 5);
    xTaskCreatePinnedToCore(Display::taskHandler, "DisplayTask", 10240, nullptr, 5, nullptr, 0);

    while (true) {
        vTaskDelay(pdTICKS_TO_MS(1));

    }

}
#ifdef __cplusplus
}
#endif
