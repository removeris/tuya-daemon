#include "system_info.h"

int get_sysinfo(payload_t* payload) {
    struct sysinfo info;
    if (sysinfo(&info) == FAILED) {
        return FAILED;
    }

    payload->total_ram = info.totalram;
    payload->free_ram = info.freeram;
    payload->sys_uptime = info.uptime;
    
    return 0;
}

int get_net_if_info(payload_t *payload) {
    struct ifaddrs *if_head;
    if (getifaddrs(&if_head) == FAILED) {
        return FAILED;
    }

    struct ifaddrs *tmp = if_head;

    int if_count = 0;
    while (tmp != NULL) {
        // Skip Loopback
        if (strcmp(tmp->ifa_name, "lo")) {
            tmp = tmp->ifa_next;
            continue;
        }
        
        struct rntl_link_stats* data_stats;
        int family;
        net_if_t *curr = &payload->net_ifs[if_count];
        

        family = tmp->ifa_addr->sa_family;

        data_stats = (struct rntl_link_stats*) tmp->ifa_data;

        strncpy(curr->name, tmp->ifa_name, NET_IF_NAME_LENGTH);
        
        char test[IPV4_MAX_LENGTH];

        

        tmp = tmp->ifa_next;
    }

    freeifaddrs(if_head);

    return 0;
}

int get_cpu_info(payload_t *payload) {
    return 0;
}