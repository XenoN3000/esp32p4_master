//
// Created by hosein nahari on 10/15/25.
//

#ifndef ESP32P4_MASTER_MQTTSUBSCRIBER_HPP
#define ESP32P4_MASTER_MQTTSUBSCRIBER_HPP

#include "IMQTTSubscriber.hpp"

namespace mqtt_subscriber {

    class MQTTSubscriber : public IMQTTSubscriber{
    public:

        static MQTTSubscriber* New_MQTTSubscriber(const char* brokerUri, const char* username) {
            return new MQTTSubscriber(brokerUri, username);
        }

        static MQTTSubscriber CreateMQTTSubscriber(const char* brokerUri, const char* username) {
            return {brokerUri, username};
        }


    protected:
        void onConnected(esp_mqtt_event_handle_t event) override {
            // Subscribe to the control topic
            esp_mqtt_client_subscribe(event->client, "v1/devices/me/telemetry", 0);

            // Publish a "hello world" message to a different topic
            publish("v1/devices/me/telemetry", "Hello from ESP32", 0, 0, 0);
        }





    private:
        MQTTSubscriber(const char* brokerUri, const char* username): IMQTTSubscriber(brokerUri, username, ""), TAG("MQTT-CLASS"){}
       [[maybe_unused]] const char* TAG;

    };

} // mqtt_subscriber

#endif //ESP32P4_MASTER_MQTTSUBSCRIBER_HPP