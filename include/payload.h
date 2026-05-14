#ifndef PAYLOAD_H
#define PAYLOAD_H

#include <stdlib.h>
#include <time.h>

#include "system_info.h"
#include "tuyalink_core.h"

#define NET_IF_ENTRY_SIZE 256
#define NET_IF_SIZE 512
#define BUF_SIZE 1024

char *make_payload(system_info_t inf, const net_if_t *net_ifs, float cpu_usage, uint32_t if_count);
void netif_to_json(char *buf, size_t buf_len, net_if_t net_if);
#endif