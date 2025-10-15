//
// Created by hosein nahari on 10/9/25.
//

#ifndef ESP32C6_SLAVE_UARTDRIVER_H
#define ESP32C6_SLAVE_UARTDRIVER_H


#include <driver/uart.h>
#include <mbcontroller.h>


// #ifdef __cplusplus
// extern "C" {
// #endif

namespace uartderiver {


    constexpr auto TAG = "UART-DRIVER";

    typedef struct {
        uart_mode_t uart_mode;
        uart_port_t port;
        int tx_pin;
        int rx_pin;
        int rts_pin;
        int cts_pin;
        int rx_size;
        int tx_size;
        int queue_size;
        QueueHandle_t *queue_handle;
        int intr_alloc_flags;
        uart_config_t uart_config;
    } uart_init_config_t;


    class UartDeriver {

    private:
    protected:
        const uart_init_config_t uart_init_config;
        mb_communication_info_t comm;
        UartDeriver(uart_init_config_t uart_config, mb_communication_info_t comm);

    public:
        ~UartDeriver() = default;

        void *handler = nullptr;
        esp_err_t uart_deriver_start(esp_err_t (*mbc_slave_create_serial)(mb_communication_info_t *config, void **ctx));
        static UartDeriver CreateUart(uart_init_config_t uic, mb_communication_info_t comm);
        static void DeleteUart(UartDeriver& uartDriver);

    };


} // uartdriver

// #ifdef __cplusplus
// }
// #endif

#endif //ESP32C6_SLAVE_UARTDRI
