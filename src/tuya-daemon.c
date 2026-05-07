#include <stdio.h>
#include "system_info.h"

int main(int argc, char** argv) {

    printf("Hello, This is Tuya Daemon speaking!.\n");

    payload_t payload;

    if (get_sysinfo(&payload) == FAILED) {
        return FAILED;
    }

    printf("Total RAM: %uB\nFree RAM: %uB\nSys uptime%ds\n",
            payload.total_ram,
            payload.free_ram,
            payload.sys_uptime);

    /*
    struct ifaddrs* net_interfaces;

    getifaddrs(&net_interfaces);
    struct ifaddrs* ifa = net_interfaces;

    while (ifa->ifa_next != NULL) {
        if (strcmp(ifa->ifa_name, "lo") == 0) {
            ifa = ifa->ifa_next;
            continue;
        }
        printf("Name: %s\n",
                ifa->ifa_name);

        struct sockaddr_in* skdrin = (struct sockaddr_in*)ifa->ifa_addr;

        struct rtnl_link_stats* stat = (struct rtnl_link_stats*) ifa->ifa_data;

        uint16_t theport = skdrin->sin_port;
        uint32_t theaddr = skdrin->sin_addr.s_addr;

        char* ip = inet_ntoa(skdrin->sin_addr);

        printf("ADDRESS: %s PORT: %d\n", ip, theport);
        if (stat != NULL) {
            printf("RX BYTES: %luB TX BYTES: %luB\n", stat->rx_bytes, stat->tx_bytes);
        }

        printf("\n\n");

        ifa = ifa->ifa_next;
    }

    freeifaddrs(net_interfaces);


    FILE* fptr = fopen("/proc/uptime", "r");

    float proc_uptime, proc_idle;

    fscanf(fptr, "%f %f", &proc_uptime, &proc_idle);
    fclose(fptr);
    
    sleep(1);

    fptr = fopen("/proc/uptime", "r");
    float proc_uptime2, proc_idle2;

    fscanf(fptr, "%f %f", &proc_uptime2, &proc_idle2);
    fclose(fptr);

    float one, two;
    one = proc_uptime2 - proc_uptime;
    two = proc_idle2 - proc_idle;

    printf("CPU usage: %f %f\n", one, two);
    */

    return 0;
}