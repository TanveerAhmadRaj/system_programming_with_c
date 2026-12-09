#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "shell.h"

int run_builtin(char **args)
{
    if (strcmp(args[0], "cd") == 0)
    {
        const char *path = args[1];

        if (path == NULL)
            path = getenv("Home");

        if (chdir(path) == -1)
            perror("cd");

        return 1;
    }
    return 0;
}