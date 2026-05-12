#ifndef LOGS_H
#define LOGS_H

#include <syslog.h>
#include <stdbool.h>
#include <unistd.h>
#include <fcntl.h>

#define DAEMON_NAME "tuya-daemon"
#define DAEMON_LOG_PATH "/tmp/tuya-daemon.log"

void logs_init(bool is_daemon);
void logs_close();
void open_logs_fd();

#endif