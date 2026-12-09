#include <stdio.h>
#include <string.h>
#include "shell.h"

int main(void)
{
    char line[256];

    while (1)
    {
        if (!read_line(line, sizeof(line)))
        { /* Ctrl+D */
            printf("\n");
            break;
        }

        if (strcmp(line, "exit") == 0)
            break;

        if (line[0] == '\0') /* khaali line */
            continue;

        run_command(line);
    }

    printf("Good bye!\n");
    return 0;
}