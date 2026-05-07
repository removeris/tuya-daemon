#include "system_info.h"

int get_sysinfo(payload_t* payload) {
    struct sysinfo info;
    if (!sysinfo(&info)) {
        payload->total_ram = info.totalram;
        payload->free_ram = info.freeram;
        payload->sys_uptime = info.uptime;
        return 0;
    }
    return FAILED;
}

int get_net_if_info(payload_t *payload) {
    return 0;
}

int get_cpu_info(payload_t *payload) {
    return 0;
}