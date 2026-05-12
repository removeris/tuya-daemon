#ifndef ARGS_H
#define ARGS_H

#include <stdbool.h>
#include <argp.h>
#include <string.h>

typedef struct {
    char   *device_id;
    char   *device_secret;
    char   *product_id;
    bool    is_daemon;
} args_t;

void parse_arguments(int argc, char **argv, args_t *args);

#endif