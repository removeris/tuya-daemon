#include <stdio.h>
#include <assert.h>

#include "args.h"
#include "daemonize.h"
#include "system_info.h"
#include "tuya_connect.h"
#include "logs.h"
#include <time.h>

#define TIMER_INTERVAL (15 * 100)


int main(int argc, char **argv) {

    args_t args = { 0 };
    parse_arguments(argc, argv, &args);

    if (args.is_daemon) {
        daemonize();
    }

    logs_init(args.is_daemon);
    

    int ret = 0;
    tuya_mqtt_context_t client;

    ret = tuya_ctx_init(&client, args);
    assert(ret == 0);

    ret = tuya_mqtt_connect(&client);
    assert(ret == 0);

    clock_t target_time = clock() + TIMER_INTERVAL;

    while (true) {
        clock_t time_now = clock();
        tuya_mqtt_loop(&client);
    
        if(time_now >= target_time) {
            send_data_to_cloud(&client, args.device_id);
            target_time = clock() + TIMER_INTERVAL;
        }
    }

    logs_close();

    return 0;
}