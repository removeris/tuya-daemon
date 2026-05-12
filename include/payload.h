#ifndef PAYLOAD_H
#define PAYLOAD_H

#include <stdlib.h>

#include "system_info.h"
#include "tuyalink_core.h"

#define BUF_SIZE 512

char *make_payload(system_info_t inf, const net_if_t *net_ifs, float cpu_usage, uint32_t if_count);

#endif