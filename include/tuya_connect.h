#ifndef TUYA_CONNECT_H
#define TUYA_CONNECT_H

#include <string.h>
#include <stdlib.h>
#include <syslog.h>

#include "tuyalink_core.h"
#include "tuya_error_code.h"

#include "system_info.h"
#include "tuya_cacert.h"
#include "payload.h"
#include "file.h"
#include "args.h"

#define SEND_DATA_TO_CLOUD "103"
#define SAVE_DATA_TO_DEVICE "102"

// SDK no prototype in includes
extern int tuyalink_message_send(tuya_mqtt_context_t *context, tuyalink_message_t *message);

void on_connected(tuya_mqtt_context_t *ctx, void *usr_data);
void on_disconnect(tuya_mqtt_context_t *ctx, void* usr_data);
void on_messages(tuya_mqtt_context_t *ctx, void* usr_data, const tuyalink_message_t *msg);

int tuya_ctx_init(tuya_mqtt_context_t *ctx, args_t args);

void send_data_to_cloud(tuya_mqtt_context_t *ctx, const char *msgid);
void send_tuya_status_msg(tuya_mqtt_context_t *ctx, char *msgid, const char *status);

char* extract_str_from_cjson(const char *data_string);

#endif