//
// Created by hosein nahari on 10/13/25.
//

#include "ModbusDriver.hpp"

#include <MQTTSubscriber.hpp>


namespace modbusdriver {

    using namespace mqtt_subscriber;
    using MBM = ModbusDriver;


    MBM::ModbusDriver(uart_init_config_t uart_config, mb_communication_info_t comm,
                      mb_parameter_descriptor_t param_descriptors[],
                      size_t param_count)
        : UartDeriver(uart_config, comm), ITask(), TAG("MODBUS-MASTER"), param_descriptors(param_descriptors) {

        message_queue = xQueueCreate(10, sizeof(ModBusMessage));

        if (message_queue == nullptr) {
            ESP_LOGE(TAG, "Failed to create message queue");
        }
        ESP_LOGI(TAG,
                 "Initializing Modbus driver , { port: %d, tx: %d, rx: %d }",
                 this ->uart_init_config.port,
                 this->uart_init_config.tx_pin,
                 this->uart_init_config.rx_pin);

        init(this->param_descriptors, param_count);

    }


    void MBM::startTask(const char *taskName, UBaseType_t priority) {
        xTaskCreate(
            start_static_task,
            taskName,
            4096,
            this,
            priority,
            nullptr
        );
    }

    esp_err_t MBM::modbus_start() {

        esp_err_t espErr = ESP_OK;

        if ((espErr = mbc_master_start(this->handler)) != ESP_OK) {
            ESP_LOGE(TAG, "mbc_master_start failed: %s", esp_err_to_name(espErr));
            mbc_master_delete(this->handler);
            vTaskDelete(nullptr);
            return espErr;
        }

        return espErr;

    }

    esp_err_t MBM::init(mb_parameter_descriptor_t param_descriptors[], size_t param_count) {
        esp_err_t espErr = ESP_OK;

        if ((espErr = uart_deriver_start(mbc_master_create_serial)) != ESP_OK) {
            ESP_LOGE(TAG, "uart_deriver_start failed: %s", esp_err_to_name(espErr));
            return espErr;
        }

        if ((espErr = config_registers(param_descriptors, param_count)) != ESP_OK) {
            ESP_LOGE(TAG, "config_registers failed: %s", esp_err_to_name(espErr));
            return espErr;
        }

        if ((espErr = modbus_start()) != ESP_OK) {
            ESP_LOGE(TAG, "modbus_start failed: %s", esp_err_to_name(espErr));
            return espErr;
        }

        ESP_LOGI(TAG, "DRIVER INIT SUCCESSFULLY !");
        return espErr;
    }

    esp_err_t MBM::config_registers(const mb_parameter_descriptor_t param_descriptors[], size_t param_count) {
        esp_err_t espErr = ESP_OK;

        if ((espErr = mbc_master_set_descriptor(this->handler, param_descriptors, param_count)) != ESP_OK) {
            ESP_LOGE(TAG, "mbc_master_set_descriptor Failed : %s ", esp_err_to_name(espErr));
            mbc_master_delete(this->handler);
            vTaskDelete(nullptr);
        }

        return espErr;
    }


    MBM::~ModbusDriver() {
        ESP_LOGI(TAG, "Destructing Modbus driver");
        if (this->handler) {
            mbc_master_stop(this->handler);
        }
        if (this->message_queue) {
            vQueueDelete(this->message_queue);
        }
        ESP_ERROR_CHECK(uart_driver_delete(this->uart_init_config.port));
    }


    ModbusDriver* MBM::New_CreateModBus(mb_parameter_descriptor_t param_descriptors[], size_t param_count,
                                        uart_init_config_t uic, mb_communication_info_t comm) {
        return new ModbusDriver {
                uic,
                comm,
                param_descriptors,
                param_count
            };
    }

    [[noreturn]] void MBM::task_main_loop() {

        ModBusMessage messageToSend{};
        messageToSend.cid = CID_HREG;

        uint16_t reg_param_value = 0;
        uint8_t reg_param_type = PARAM_TYPE_U16;


        auto mqtt_sub = MQTTSubscriber::CreateMQTTSubscriber(CONFIG_MQTT_BROKER_URI, CONFIG_MQTT_ACCESS_TOKEN);

        SemaphoreHandle_t mutex = xSemaphoreCreateMutex();

        while (true) {

            esp_err_t espErr = ESP_OK;
            xSemaphoreTake(mutex, portMAX_DELAY);
            ESP_LOGI(TAG, "Read to Holding REG With CID %d }", CID_HREG );
            if ((espErr = mbc_master_get_parameter(handler, CID_HREG, reinterpret_cast<uint8_t *>(&reg_param_value), &reg_param_type)) != ESP_OK){
                ESP_LOGE(TAG, "Failed to Read holding register: %s", esp_err_to_name(espErr));
            }



            char temp[32] = {'\000'};

            memset(temp, 0, 32);




            new_adc_value = reg_param_value;
            xSemaphoreGive(mutex);

            sprintf(temp, "{\"adc_value\":%d}", new_adc_value);
            ESP_LOGI(TAG, "Holding REG Value is : %d", reg_param_value );


            if (!espErr) {

                if (xQueueSend(this->message_queue, &messageToSend, pdMS_TO_TICKS(10)) != pdPASS) {
                    ESP_LOGW(TAG, "Failed to send ADC value to queue");
                }
                else {

                    while (!mqtt_sub.isConnected()) {
                        mqtt_sub.connect();
                        ESP_LOGI(TAG, "%d", mqtt_sub.isConnected());
                    }

                    if (mqtt_sub.isConnected())
                    mqtt_sub.publish("v1/devices/me/telemetry", temp, 0, 0, 0);




                    ESP_LOGI(TAG, "send Received ADC value to Queue: %d", reg_param_value);
                }
            }


            vTaskDelay(pdMS_TO_TICKS(10000));
        }
    }


} // modbusdriver
