#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>

int read_line(char *buf, size_t size);

void run_command(char *line);

#endif