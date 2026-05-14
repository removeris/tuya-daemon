#ifndef TUYA_CONNECT_H
#define TUYA_CONNECT_H

#define SEND_DATA_TO_CLOUD  "\"actionCode\":\"103\""
#define SAVE_DATA_TO_DEVICE "\"actionCode\":\"102\""

#include "tuyalink_core.h"
#include "args.h"

void on_connected(tuya_mqtt_context_t *ctx, void *usr_data);
void on_disconnect(tuya_mqtt_context_t *ctx, void* usr_data);
void on_messages(tuya_mqtt_context_t *ctx, void* usr_data, const tuyalink_message_t *msg);

int tuya_ctx_init(tuya_mqtt_context_t *ctx, args_t args);

void send_data_to_cloud(tuya_mqtt_context_t *ctx, const char *dev_id);
void send_tuya_status_msg(tuya_mqtt_context_t *ctx, const char *dev_id, const char *status);

char* extract_str_from_cjson(const char *data_string);

#endif