#include "system_info.h"

#include <sys/sysinfo.h>
#include <sys/types.h>

#include <string.h>
#include <stdio.h>
#include <unistd.h>

#include <linux/if_link.h>
#include <ifaddrs.h>
#include <arpa/inet.h>

int get_sysinfo(system_info_t *system_info) {
    struct sysinfo info;
    if (sysinfo(&info) == FAILED) {
        return FAILED;
    }

    system_info->total_ram = info.totalram;
    system_info->free_ram = info.freeram;
    system_info->sys_uptime = info.uptime;
    
    return 0;
}

int get_net_if_info(net_if_t *net_ifs) {
    memset(net_ifs, 0, sizeof(net_if_t) * NET_IF_MAX_COUNT);
    struct ifaddrs *if_head;
    if (getifaddrs(&if_head) == FAILED) {
        return FAILED;
    }

    struct ifaddrs *tmp = if_head;
    int if_count = -1;
    while (tmp != NULL) {
        // Skip Loopback
        if (strcmp(tmp->ifa_name, "lo") == 0) {
            tmp = tmp->ifa_next;
            continue;
        }
        if_count++;
        const struct rtnl_link_stats *data_stats = NULL;
        struct sockaddr_in *tmp_adr = NULL;
        struct sockaddr_in *tmp_nmask = NULL;
        int family;
        net_if_t *curr = &net_ifs[if_count];
        
        family = tmp->ifa_addr->sa_family;
        if (family != AF_INET && family != AF_PACKET) {
            tmp = tmp->ifa_next;
            continue;
        }
        curr->family = family;

        for (int i = 0; i < if_count; i++) {
            if (strcmp(tmp->ifa_name, net_ifs[i].name) == 0 &&
                family != net_ifs[i].family) {
                curr = &net_ifs[i];
                if_count--;
                break;
            } 
        }

        tmp_adr = (struct sockaddr_in*)tmp->ifa_addr;
        tmp_nmask = (struct sockaddr_in*)tmp->ifa_netmask;
        
        strncpy(curr->name, tmp->ifa_name, IF_NAMESIZE);
        
        inet_ntop(family, &tmp_adr->sin_addr, curr->ipv4_ip, INET_ADDRSTRLEN);
        inet_ntop(family, &tmp_nmask->sin_addr, curr->ipv4_netmask, INET_ADDRSTRLEN);
        
        if (family == AF_PACKET) {
            data_stats = (struct rtnl_link_stats*) tmp->ifa_data;
            curr->rx_data_amount = data_stats->rx_bytes;
            curr->tx_data_amount = data_stats->tx_bytes;
        }

        tmp = tmp->ifa_next;
    }

    freeifaddrs(if_head);

    return if_count;
}

int get_cpu_info(float *cpu_usage) {
    cpu_stat_t st1, st2;

    read_proc_stat(&st1);
    sleep(1);
    read_proc_stat(&st2);

    uint64_t idle_dt = st2.idle - st1.idle;
    uint64_t total_dt = get_total_cpu_time(st2) - get_total_cpu_time(st1);

    *cpu_usage = (1.0f - (float) idle_dt / total_dt) * 100.f;

    return 0;
}

int read_proc_stat(cpu_stat_t *st) {
    FILE* fptr;

    fptr = fopen("/proc/stat", "r");

    fscanf(fptr, "cpu %lu %lu %lu %lu %lu %lu %lu %lu",
                &st->user,
                &st->nice,
                &st->system,
                &st->idle,
                &st->iowait,
                &st->irq,
                &st->softirq,
                &st->steal);

    fclose(fptr);

    return 0;
}

int get_total_cpu_time(cpu_stat_t st) {
    return st.user + st.nice + st.system + st.irq + st.softirq + st.steal + st.idle;
}