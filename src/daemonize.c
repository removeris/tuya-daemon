#include "daemonize.h"

void daemonize(void) {

    switch (fork()) {
        case -1: exit(EXIT_FAILURE);
        case  0: break;
        default: _exit(EXIT_SUCCESS);
    }

    if (setsid() == -1) {
        return exit(-1);
    }

    switch (fork()) {
        case -1: exit(EXIT_FAILURE);
        case  0: break;
        default: _exit(EXIT_SUCCESS);
    }
    
    umask(0);
    chdir("/");

    signal(SIGHUP, SIG_IGN);

    int max_fd = sysconf(_SC_OPEN_MAX);
    for (int fd = 0; fd < max_fd; fd++) {
        close(fd);
    }

    open_logs_fd();

    int null_fd = open("/dev/null", O_RDWR);
    if (null_fd != -1) {
        dup2(null_fd, STDIN_FILENO);
        dup2(null_fd, STDOUT_FILENO);
        dup2(null_fd, STDERR_FILENO);
        if (null_fd > STDERR_FILENO) close(null_fd);
    }

    syslog(LOG_INFO, "Tuya Daemon started.");
}