#include <string.h>
#include "shell.h"

int parse_line(char *line, char **args, int max_args)
{
    int count = 0;
    char *word = strtok(line, " \t");

    while (word != NULL && count < max_args - 1)
    {
        args[count] = word;
        count++;
        word = strtok(NULL, " \t");
    }

    args[count] = NULL;
    return count;
}