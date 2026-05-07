#ifndef SYSTEM_INFO_H
#define SYSTEM_INFO_H

#include <sys/sysinfo.h>
#include <sys/types.h>

#include <stddef.h>
#include <string.h>

#include <linux/if_link.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define FAILED -1

#define IPV4_MAX_LENGTH 16
#define NET_IF_MAX_COUNT 32
#define NET_IF_NAME_LENGTH 64

typedef struct net_if {
    char      name[NET_IF_NAME_LENGTH];
    char      ipv4_ip[IPV4_MAX_LENGTH];
    char      ipv4_netmask[IPV4_MAX_LENGTH];
    u_int32_t tx_data_amount;
    u_int32_t rx_data_amount;
} net_if_t;

typedef struct payload {
    u_int32_t   total_ram;
    u_int32_t   free_ram;
    int32_t     sys_uptime;
    net_if_t    net_ifs[NET_IF_MAX_COUNT];
} payload_t;

int get_sysinfo(payload_t *payload);
int get_net_if_info(payload_t *payload);
int get_cpu_info(payload_t *payload);

#endif