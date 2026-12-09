#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>

#define MAX_ARGS 64
int read_line(char *buf, size_t size);

int parse_line(char *line, char **args, int max_args);

void run_command(char **args);

int run_builtin(char **args);

#endif