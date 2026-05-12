#include <stdio.h>
#include <assert.h>

#include "system_info.h"
#include "tuya_connect.h"

int main(int argc, char** argv) {

    int ret = 0;
    tuya_mqtt_context_t client;

    ret = tuya_ctx_init(&client);
    assert(ret == 0);

    ret = tuya_mqtt_connect(&client);
    assert(ret == 0);

    while (true) {
        tuya_mqtt_loop(&client);
    }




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
        printf("Name: %s\nIP: %s\nNetmask: %s\nRX: %uB TX: %uB\n\n",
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

    return 0;
}