#include "logs.h"

void redirect_stdio_to_null() {
    int null_fd = open("/dev/null", O_RDWR);
    if (null_fd != -1) {
        dup2(null_fd, STDIN_FILENO);
        dup2(null_fd, STDOUT_FILENO);
        dup2(null_fd, STDERR_FILENO);
        if (null_fd > STDERR_FILENO) close(null_fd);
    }
}

void logs_init(bool is_daemon) {
    int options = LOG_PID;
    if (!is_daemon) {
        options |= LOG_PERROR;
    }

    openlog(DAEMON_NAME, options, LOG_DAEMON);
}

void logs_close() {
    closelog();
}