#include "payload.h"

char *make_payload(system_info_t inf, const net_if_t *net_ifs, float cpu_usage, uint32_t if_count) {
    char net_str[256] = {0};

    for (uint32_t i = 0; i < if_count; i++) {
        if(net_ifs[i].name[0] == '\0') {
            break;
        }

        char entry[128];
        int e = 0;
        
        e += snprintf(entry + e, sizeof(entry), "%s: ", net_ifs[i].name);
        
        if (net_ifs[i].ipv4_ip[0] != '\0') {
            e += snprintf(entry + e, sizeof(entry) - e, "ip:%s ", net_ifs[i].ipv4_ip);
        }
        
        if (net_ifs[i].ipv4_netmask[0] != '\0') {
            e += snprintf(entry + e, sizeof(entry) - e, "mask:%s ", net_ifs[i].ipv4_netmask);
        }
        
        snprintf(entry + e, sizeof(entry) - e, "rx:%u tx:%u | ", net_ifs[i].rx_data_amount, net_ifs[i].tx_data_amount);
        
        strncat(net_str, entry, sizeof(net_str) - strlen(net_str) - 1);
    }

    char *buf = malloc(512);
    if (buf == NULL) return NULL;

    int offset = 0;
    offset += snprintf(buf + offset, 512 - offset, "{\"actionCode\":\"send_data\",\"outputParams\":{");
    offset += snprintf(buf + offset, 512 - offset, "\"total_ram\":%u,", inf.total_ram);
    offset += snprintf(buf + offset, 512 - offset, "\"free_ram\":%u,", inf.free_ram);
    offset += snprintf(buf + offset, 512 - offset, "\"sys_uptime\":%d,", inf.sys_uptime);
    offset += snprintf(buf + offset, 512 - offset, "\"network_if\":\"%s\",", net_str);
    snprintf(buf + offset, 512 - offset, "\"cpu_usage\":%.2f}}", cpu_usage);

    return buf;
}