//
// Created by hosein nahari on 10/15/25.
//

#include "MQTTSubscriber.hpp"
#include "IMQTTSubscriber.hpp"
#include "../../../../../../../../usr/local/Cellar/esp/esp-idf/components/tcp_transport/private_include/esp_transport_internal.h"

namespace mqtt_subscriber {
    using imqt = IMQTTSubscriber;


    imqt::IMQTTSubscriber(const char *brokerUri, const char *username, const char *password) : client(nullptr),
        brokerUri(brokerUri), username(username), password(password) {

        this->start();
    }

    void imqt::publish(const char *topic, const char *data, int len, int qos, int retain) {
        if (client == nullptr) {
            ESP_LOGE(TAG, "client is null");
            return;
        }
        esp_mqtt_client_publish(client, topic, data, len, qos, retain);
        ESP_LOGI(TAG, "publish success %s, %s" ,data, topic);
    }


    void imqt::mqttEventHandler(void* handler_args, esp_event_base_t base, int32_t event_id, void* event_data) {
        auto* mqttClient = static_cast<IMQTTSubscriber*>(handler_args);
        auto* event = static_cast<esp_mqtt_event_handle_t>(event_data);

        switch (static_cast<esp_mqtt_event_id_t>(event_id)) {
        case MQTT_EVENT_CONNECTED:      mqttClient->onConnected(event); break;
        case MQTT_EVENT_DISCONNECTED:   mqttClient->onDisconnected(event); break;
        case MQTT_EVENT_DATA:           mqttClient->onData(event); break;
        case MQTT_EVENT_ERROR:          mqttClient->onError(event); break;
        case MQTT_EVENT_SUBSCRIBED:     mqttClient->onSubscribed(event); break;
        case MQTT_EVENT_UNSUBSCRIBED:   mqttClient->onUnsubscribed(event); break;
        case MQTT_EVENT_PUBLISHED:      mqttClient->onPublished(event); break;
        case MQTT_EVENT_BEFORE_CONNECT: mqttClient->onBeforeConnect(event); break;
        default:                        mqttClient->onDefaultEvent(event); break;
        }
    }

    void imqt::start() {
        mqttConfig.broker.address.uri = "mqtt://thingspod.com";
        mqttConfig.broker.address.port = 31883;
        // mqttConfig.broker.address.transport = MQTT_TRANSPORT_OVER_TCP;
        mqttConfig.credentials.username = username;
        // mqttConfig.credentials.authentication.password = password;

        ESP_LOGI(TAG, "init client");
        this->client = esp_mqtt_client_init(&mqttConfig);
        ESP_LOGI(TAG, "mqtt client is null chet %d", client == nullptr);
        esp_mqtt_client_register_event(client,
                                       static_cast<esp_mqtt_event_id_t>(ESP_EVENT_ANY_ID),
                                       mqttEventHandler,
                                       this);
        esp_mqtt_client_start(client);
    }



    void imqt::onConnected(esp_mqtt_event_handle_t event) { ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED"); }

    void imqt::onDisconnected(esp_mqtt_event_handle_t event) { ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED"); }

    void imqt::onData(esp_mqtt_event_handle_t event) { ESP_LOGI(TAG, "MQTT_EVENT_DATA"); }

    void imqt::onError(esp_mqtt_event_handle_t event) { ESP_LOGE(TAG, "MQTT_EVENT_ERROR"); }

    void imqt::onSubscribed(esp_mqtt_event_handle_t event) {
        ESP_LOGI(TAG, "MQTT_EVENT_SUBSCRIBED, msg_id=%d", event->msg_id);
    }

    void imqt::onUnsubscribed(esp_mqtt_event_handle_t event) {
        ESP_LOGI(TAG, "MQTT_EVENT_UNSUBSCRIBED, msg_id=%d", event->msg_id);
    }

    void imqt::onPublished(esp_mqtt_event_handle_t event) {
        ESP_LOGI(TAG, "MQTT_EVENT_PUBLISHED, msg_id=%d", event->msg_id);
    }

    void imqt::onBeforeConnect(esp_mqtt_event_handle_t event) { ESP_LOGI(TAG, "MQTT_EVENT_BEFORE_CONNECT"); }

    void imqt::onDefaultEvent(esp_mqtt_event_handle_t event) { ESP_LOGI(TAG, "Other event id:%d", event->event_id); }


} // mqtt_subscriber
