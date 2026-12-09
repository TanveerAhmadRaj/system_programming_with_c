#include <stdio.h>
#include <string.h>
#include "shell.h"

int main(void)
{
    char line[256];
    char *args[MAX_ARGS];
    while (1)
    {
        if (!read_line(line, sizeof(line)))
        { /* Ctrl+D */
            printf("\n");
            break;
        }

        int count = parse_line(line, args, MAX_ARGS);
        if (count == 0)
            continue;

        if (strcmp(line, "exit") == 0)
            break;

        if (line[0] == '\0') /* khaali line */
            continue;
        if (run_builtin(args))
            continue;

        int code = run_command(args);
        if (code != 0)
            printf("[exit code: %d]\n", code);
    }

    printf("Good bye!\n");
    return 0;
}