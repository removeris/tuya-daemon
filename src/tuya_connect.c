#include "tuya_connect.h"

void on_connected(tuya_mqtt_context_t *ctx, void *usr_data) {



}

void on_disconnect(tuya_mqtt_context_t *ctx, void* usr_data) {



}

void on_messages(tuya_mqtt_context_t *ctx, void* usr_data, const tuyalink_message_t *msg) {



}

int tuya_ctx_init(tuya_mqtt_context_t *ctx) {
    tuya_mqtt_config_t cfg = {
        .host = "m1.tuyacn.com",
        .port = 8883,
        .cacert = tuya_cacert_pem,
        .cacert_len = sizeof(tuya_cacert_pem),
        .device_id = deviceId,
        .device_secret = deviceSecret,
        .keepalive = 60,
        .timeout_ms = 2000,
        .on_connected = on_connected,
        .on_disconnect = on_disconnect,
        .on_messages = on_messages
    };
}