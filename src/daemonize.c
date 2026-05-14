#include "daemonize.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <syslog.h>
#include "logs.h"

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

    redirect_stdio_to_null();

    syslog(LOG_INFO, "Tuya Daemon started.");
}