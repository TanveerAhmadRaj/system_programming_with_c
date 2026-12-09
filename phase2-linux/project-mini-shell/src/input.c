#include <stdio.h>
#include <string.h>
#include "shell.h"

int read_line(char *buf, size_t size)
{
    printf("tanveer-shell>");
    fflush(stdout);

    if (fgets(buf, (int)size, stdin) == NULL)
        return 0;

    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}