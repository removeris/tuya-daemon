#include "file.h"

#include <stdio.h>

int save_log(const char* text) {
    FILE* fptr = fopen(LOG_PATH, "a+");

    if (fptr == NULL) {
        return -1;
    }

    fprintf(fptr, "%s\n", text);
    fclose(fptr);

    return 0;
}