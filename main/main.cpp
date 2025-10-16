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
    auto modbus = ModbusDriver::New_CreateModBus(param, 1, Default_UIC(), Default_Comm());
    auto wifi = WifiDriver::CreateWiFiDriver(CONFIG_ESP_WIFI_SSID,CONFIG_ESP_WIFI_PASSWORD);


    modbus->startTask("MODBUS-MASTER", 5);
    // xTaskCreatePinnedToCore(Display::taskHandler, "DisplayTask", 10240, nullptr, 5, nullptr, 0);
    wifi.init();

    while (true) {
        vTaskDelay(pdTICKS_TO_MS(1));

    }

}
#ifdef __cplusplus
}
#endif
