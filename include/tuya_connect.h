#ifndef TUYA_CONNECT_H
#define TUYA_CONNECT_H

#include "tuyalink_core.h"
#include "tuya_error_code.h"
#include "tuya_log.h"

#include "dev_data.h"

void on_connected(tuya_mqtt_context_t *ctx, void *usr_data);
void on_disconnect(tuya_mqtt_context_t *ctx, void* usr_data);
void on_messages(tuya_mqtt_context_t *ctx, void* usr_data, const tuyalink_message_t *msg);

int tuya_ctx_init(tuya_mqtt_context_t *ctx);


#endif