#include "tuya_connect.h"

void on_connected(tuya_mqtt_context_t *ctx, void *usr_data) {
    syslog(LOG_INFO, "Connected to Tuya Cloud\n");
}

void on_disconnect(tuya_mqtt_context_t *ctx, void* usr_data) {
    syslog(LOG_INFO, "Disconnected from Tuya Cloud\n");
}

void on_messages(tuya_mqtt_context_t *ctx, void* usr_data, const tuyalink_message_t *msg) {

    syslog(LOG_INFO, "Message from Tuya Cloud received.\n");
    if (msg->type == THING_TYPE_ACTION_EXECUTE) {
        if (msg->data_string && strstr(msg->data_string, SEND_DATA_TO_CLOUD)) {
            send_data_to_cloud(ctx, msg->msgid);
        }
        if (msg->data_string && strstr(msg->data_string, SAVE_DATA_TO_DEVICE)) {
            char *data = extract_str_from_cjson(msg->data_string);

            if (data == NULL || save_log(data) == -1) {
                send_tuya_status_msg(ctx, msg->msgid, "ERROR");
                syslog(LOG_ERR, "Error while saving to /tmp/tuya-action.log.\n");
            } else {
                send_tuya_status_msg(ctx, msg->msgid, "SUCCESS!");
                syslog(LOG_INFO, "Message saved to /tmp/tuya-action.log successfully.\n");
            }

            free(data);
        }
    }
}

int tuya_ctx_init(tuya_mqtt_context_t *ctx, args_t args) {
    tuya_mqtt_config_t cfg = {
        .host = "m1.tuyacn.com",
        .port = 8883,
        .cacert = tuya_cacert_pem,
        .cacert_len = cacert_len,
        .device_id = args.device_id,
        .device_secret = args.device_secret,
        .keepalive = 60,
        .timeout_ms = 2000,
        .on_connected = on_connected,
        .on_disconnect = on_disconnect,
        .on_messages = on_messages
    };

    int ret = tuya_mqtt_init(ctx, &cfg);

    return ret;
}

void send_data_to_cloud(tuya_mqtt_context_t *ctx, const char *msgid) {
    system_info_t sysinfo;
    net_if_t net_ifs[NET_IF_MAX_COUNT];
    uint16_t if_count;
    float cpu_usage;

    get_sysinfo(&sysinfo);
    if_count = get_net_if_info(net_ifs);
    get_cpu_info(&cpu_usage);

    tuyalink_message_t message = {
        .type    = THING_TYPE_ACTION_EXECUTE_RSP,
        .msgid   = (char *) msgid
    };

    char* payload = make_payload(sysinfo, net_ifs, cpu_usage, if_count);
    if (payload != NULL) {
        message.data_string = payload;
    } else {
        message.data_string = "Error.\n";
        syslog(LOG_ERR, "System information gathering failed.\n");
    }

    tuyalink_message_send(ctx, &message);
    syslog(LOG_INFO, "System information sent to Tuya Cloud\n");

    free(payload);
}

char* extract_str_from_cjson(const char *data_string) {
    char *res = NULL;
    
    cJSON *root = cJSON_Parse(data_string);
    cJSON *input_params = cJSON_GetObjectItem(root, "inputParams");
    const cJSON *text = cJSON_GetObjectItem(input_params, "data");

    if (text != NULL && cJSON_IsString(text)) {
        res = strdup(text->valuestring); 
    }

    cJSON_Delete(root);
    return res;
}

void send_tuya_status_msg(tuya_mqtt_context_t *ctx, char *msgid, const char *status) {
    
    char the_status[128];

    snprintf(the_status, 128, "{\"actionCode\":\"save_to_device\",\"outputParams\": {\"status\": \"%s\"}}", status);

    tuyalink_message_t message = {
        .msgid = msgid,
        .type = THING_TYPE_ACTION_EXECUTE_RSP,
        .data_string = the_status
    };

    tuyalink_message_send(ctx, &message);
}