#ifndef SYSTEM_INFO_H
#define SYSTEM_INFO_H

#include <sys/sysinfo.h>
#include <sys/types.h>

#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

#include <linux/if_link.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <net/if.h>

#define FAILED -1

#define NET_IF_MAX_COUNT 16

typedef struct net_if {
    char      name[IF_NAMESIZE];
    char      ipv4_ip[INET_ADDRSTRLEN];
    char      ipv4_netmask[INET_ADDRSTRLEN];
    int       family;
    u_int32_t tx_data_amount;
    u_int32_t rx_data_amount;
} net_if_t;

typedef struct system_info {
    u_int32_t total_ram;
    u_int32_t free_ram;
    int32_t   sys_uptime;
} system_info_t;

typedef struct payload {
    u_int32_t   total_ram;
    u_int32_t   free_ram;
    int32_t     sys_uptime;
    net_if_t    net_ifs[NET_IF_MAX_COUNT];
} payload_t;

typedef struct cpu_stat {
    uint64_t user,
             nice,
             system,
             idle,
             iowait,
             irq,
             softirq,
             steal;
} cpu_stat_t;

int get_sysinfo(system_info_t *system_info);
int get_net_if_info(net_if_t *net_ifs);
int get_cpu_info(float *cpu_usage);
int read_proc_stat(cpu_stat_t *st);
int get_total_cpu_time(cpu_stat_t st);

#endif