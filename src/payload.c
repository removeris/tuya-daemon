#include "payload.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char *make_payload(system_info_t inf, const net_if_t *net_ifs, float cpu_usage, uint32_t if_count) {
    char net_str[NET_IF_SIZE] = {0};

    for (uint32_t i = 0; i < if_count; i++) {
        char entry[NET_IF_ENTRY_SIZE] = {'\0'};

        netif_to_json(entry, NET_IF_ENTRY_SIZE, net_ifs[i]);

        if (i != if_count - 1) {
            strcat(entry, ",");
        }
        
        strncat(net_str, entry, sizeof(net_str) - strlen(net_str) - 1);
    }

    char *buf = malloc(sizeof(char) * BUF_SIZE);
    if (buf == NULL) return NULL;

    int offset = 0;

    offset += snprintf(buf + offset, BUF_SIZE - offset, "{\"total_ram\":{\"value\": %lu},", inf.total_ram);
    offset += snprintf(buf + offset, BUF_SIZE - offset, "\"free_ram\":{\"value\": %lu},",   inf.free_ram);
    offset += snprintf(buf + offset, BUF_SIZE - offset, "\"sys_uptime\":{\"value\": %u},",  inf.sys_uptime);
    offset += snprintf(buf + offset, BUF_SIZE - offset, "\"cpu_usage\":{\"value\":%.2f},",  cpu_usage);
    offset += snprintf(buf + offset, BUF_SIZE - offset, "\"network_interfaces\":[%s]",      net_str);
    snprintf(buf + offset, BUF_SIZE - offset, "}");

    return buf;
}

void netif_to_json(char *buf, size_t buf_len, net_if_t net_if) {
    snprintf(buf, buf_len, 
    "\"{"
        "\\\"name\\\": \\\"%s\\\","
        "\\\"ip_addr\\\": \\\"%s\\\","
        "\\\"netmask\\\": \\\"%s\\\","
        "\\\"rx\\\": %u,"
        "\\\"tx\\\": %u"
    "}\"", net_if.name, net_if.ipv4_ip, net_if.ipv4_netmask, net_if.rx_data_amount, net_if.tx_data_amount);
}