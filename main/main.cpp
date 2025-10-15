//
// Created by hosein nahari on 10/13/25.
//

#include "main.hpp"
#include "ITask.hpp"
#include "ModbusDriver.hpp"
#include "Display.h"
using namespace modbusdriver;
#ifdef __cplusplus
extern "C" {
#endif

    mb_parameter_descriptor_t param[] = { Default_Parameter_Descriptor()};

 void app_main(void)
{

    auto modbus = ModbusDriver::New_CreateModBus(param, 1,  Default_UIC(), Default_Comm());

    modbus->startTask("MODBUS-MASTER", 5);
    xTaskCreatePinnedToCore(Display::taskHandler, "DisplayTask", 10240, nullptr, 5, nullptr,0);
}
#ifdef __cplusplus
   }
#endif