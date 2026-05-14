#include "signal_hander.h"

volatile sig_atomic_t sig_status = 1;

void sig_handler(int signum) {
    sig_status = 0;
}