//
// Created by hosein nahari on 10/9/25.
//

#include "UartDeriver.h"

#include <esp_log.h>
#include <driver/uart.h>


// #ifdef __cplusplus
// extern "C" {
// #endif


namespace uartderiver {

    UartDeriver UartDeriver::CreateUart(uart_init_config_t uic, mb_communication_info_t comm) {
        return UartDeriver{
                uic,
                comm
            };
    }

    UartDeriver::UartDeriver(uart_init_config_t uart_config,
                             mb_communication_info_t comm) : uart_init_config(uart_config), comm(comm) {
        ESP_LOGI(TAG,
                 "Initializing UART driver , { port: %d, tx: %d, rx: %d }",
                 this ->uart_init_config.port,
                 this->uart_init_config.tx_pin,
                 this->uart_init_config.rx_pin);
    }

    esp_err_t UartDeriver::uart_deriver_start(
        esp_err_t (*mbc_create_serial)(mb_communication_info_t *config, void **ctx)
    ) {

        esp_err_t espErr = ESP_OK;




        if ((espErr = uart_param_config(this->uart_init_config.port, &(this->uart_init_config.uart_config))) !=
            ESP_OK) {
            ESP_LOGE(TAG, "uart_param_config failed: %s", esp_err_to_name(espErr));
            return espErr;
        }


        if ((espErr = uart_set_pin(this->uart_init_config.port,
                                   this->uart_init_config.tx_pin,
                                   this->uart_init_config.rx_pin,
                                   this->uart_init_config.rts_pin,
                                   this->uart_init_config.cts_pin)) != ESP_OK) {
            ESP_LOGE(TAG, "uart_set_pin failed: %s", esp_err_to_name(espErr));
            return espErr;
        }


        if (((espErr = mbc_create_serial(&this->comm, &this->handler)) != ESP_OK) || handler == nullptr) {
            ESP_LOGE(TAG, "mbc_slave_create_serial failed: %s", esp_err_to_name(espErr));
            vTaskDelete(nullptr);
            return espErr;
        }

        if ((espErr = uart_set_mode(this->uart_init_config.port, this->uart_init_config.uart_mode)) != ESP_OK) {
            ESP_LOGE(TAG, "uart_set_mod failed %s", esp_err_to_name(espErr));
            return espErr;
        }

        ESP_LOGI(TAG, "UART initialized successfully.");
        return espErr;
    }


    void UartDeriver::DeleteUart(UartDeriver& uartDriver) {
        uartDriver.~UartDeriver();
    }

} // uartdriver


// #ifdef __cplusplus
//     }
// #endif
