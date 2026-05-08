#include <stdio.h>
#include "system_info.h"

int main(int argc, char** argv) {

    struct system_info info;
    if (get_sysinfo(&info) == FAILED) {
        return FAILED;
    }

    printf("System info:\n\nTotal RAM: %uB\nFree RAM: %uB\nSys uptime: %ds\n",
            info.total_ram,
            info.free_ram,
            info.sys_uptime);

    net_if_t net_ifs[NET_IF_MAX_COUNT];
    memset(net_ifs, 0, sizeof(net_if_t) * NET_IF_MAX_COUNT);
    
    int if_count = get_net_if_info(net_ifs);

    printf("\nNetwork interfaces:\n\n");
    for (int i = 0; i < if_count; i++) {
        net_if_t *cur = &net_ifs[i];
        printf("Name: %s\nIP: %s\nNetmask: %s\nRX: %u TX: %u\n\n",
                cur->name,
                cur->ipv4_ip,
                cur->ipv4_netmask,
                cur->rx_data_amount,
                cur->tx_data_amount);
    }

    float cpu_usage;
    get_cpu_info(&cpu_usage);

    printf("CPU usage:\n");
    printf("%.2f%%\n", cpu_usage);


    

    /*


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