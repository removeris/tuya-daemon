#include "args.h"

#include <argp.h>
#include <string.h>

static char doc[]      = "Tuya daemon program";

static struct argp_option options[] = {
    { "device-id",     'd', "DEVICE_ID",     0, "Tuya device ID",                       0 },
    { "device-secret", 's', "DEVICE_SECRET", 0, "Tuya device secret",                   0 },
    { "product-id",    'p', "PRODUCT_ID",    0, "Tuya product ID",                      0 },
    { "daemon",        'D', NULL,            0, "Flag to run as daemon (Optional)",     0 },
    { 0 }
};

static error_t parse_args(int key, char *arg, struct argp_state *state) {
    args_t *args = state->input;

    switch (key) {
        case 'd': args->device_id      = arg;  break;
        case 's': args->device_secret  = arg;  break;
        case 'p': args->product_id     = arg;  break;
        case 'D': args->is_daemon      = true; break;

        case ARGP_KEY_END:
            if (!args->device_id) {
                argp_error(state, "device-id is required.");
            }
            if (!args->device_secret) {
                argp_error(state, "device-secret is required.");
            }
            if (!args->product_id) {
                argp_error(state, "product-id is required.");
            }
            break;

        default:
            return ARGP_ERR_UNKNOWN;
    }

    return 0;
}

static struct argp argp = { options, parse_args, NULL, doc, 0, 0, 0 };

void parse_arguments(int argc, char **argv, args_t *args) {
    argp_parse(&argp, argc, argv, 0, 0, args);
}