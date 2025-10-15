//
// Created by hosein nahari on 10/13/25.
//

#ifndef ESP32P4_MASTER_MODBUSDRIVER_H
#define ESP32P4_MASTER_MODBUSDRIVER_H

#include <ITask.hpp>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <driver/gpio.h>
#include <freertos/queue.h>
#include <driver/uart.h>
#include <mbcontroller.h>

#include "UartDeriver.h"
#include "message.h"

extern uint16_t new_adc_value;


namespace modbusdriver {
    using namespace uartderiver;
    using namespace itask;


    constexpr uart_config_t Default_UartConfig() {
        return {
                .baud_rate = MB_BAUD_RATE,
                .data_bits = UART_DATA_8_BITS,
                .parity = UART_PARITY_DISABLE,
                .stop_bits = UART_STOP_BITS_1,
                .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
                .source_clk = UART_SCLK_DEFAULT,
            };
    }

    constexpr uart_init_config_t Default_UIC() {
        return (uart_init_config_t){
                .uart_mode = UART_MODE_RS485_HALF_DUPLEX,
                .port = MB_PORT_NUM,
                .tx_pin = MB_TX_PIN,
                .rx_pin = MB_RX_PIN,
                .rts_pin = MB_RTS_PIN,
                .cts_pin = MB_CTS_PIN,
                .rx_size = 4,
                .tx_size = 4,
                .queue_size = 0,
                .queue_handle = nullptr,
                .intr_alloc_flags = 0,
                .uart_config = Default_UartConfig(),
            };
    }

    constexpr mb_communication_info_t Default_Comm() {
        return (mb_communication_info_t){
                .ser_opts = (mb_serial_opts_t){
                    .mode = MB_RTU,
                    .port = MB_PORT_NUM,
                    .uid = 1,
                    .response_tout_ms = 1000,
                    .test_tout_us = 2000,
                    .baudrate = MB_BAUD_RATE,
                    .parity = MB_PARITY_NONE,
                },
            };
    }

    constexpr mb_parameter_descriptor_t Default_Parameter_Descriptor() {
        return {
                .cid = CID_HREG,
                .param_key = "Holding_Reg",
                .param_units = "Value",
                .mb_slave_addr = SLAVE_ID,
                .mb_param_type = MB_PARAM_HOLDING,
                .mb_reg_start = HREG_ADDR,
                .mb_size = 1,
                .param_offset = 0,
                .param_type = PARAM_TYPE_U16,
                .param_size = sizeof(uint16_t),
                .param_opts = {
                    .opt1 = 0,
                    .opt2 = 0,
                    .opt3 = 0,
                },
                .access = PAR_PERMS_READ_WRITE
            };
    }

    class ModbusDriver : public UartDeriver, ITask {


    public:
        ~ModbusDriver();

        static ModbusDriver* New_CreateModBus(mb_parameter_descriptor_t param_descriptors[],
                                              size_t param_count,
                                              uart_init_config_t uic,
                                              mb_communication_info_t comm);

        void startTask(const char *taskName, UBaseType_t priority) override;
    private:
        const char *TAG;
        QueueHandle_t message_queue;
        mb_parameter_descriptor_t *param_descriptors;

        [[noreturn]] void task_main_loop() override;

        ModbusDriver(uart_init_config_t uart_config, mb_communication_info_t comm,
                     mb_parameter_descriptor_t param_descriptors[],
                     size_t param_count = 1);

        esp_err_t init(mb_parameter_descriptor_t param_descriptors[],
                       size_t param_count = 1);

        esp_err_t config_registers(const mb_parameter_descriptor_t param_descriptors[], size_t param_count = 1);


        esp_err_t modbus_start();

    };


} // modbusdriver

#endif //ESP32P4_MASTER_MODBUSDRIVER_H
