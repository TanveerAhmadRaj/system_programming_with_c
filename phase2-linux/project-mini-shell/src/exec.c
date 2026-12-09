#include <stdio.h>
#include <stdlib.h>   /* exit */
#include <unistd.h>   /* fork, execvp */
#include <sys/wait.h> /* wait */
#include "shell.h"

void run_command(char **args)
{
    pid_t pid = fork();

    if (pid == -1)
    { /* fork fail */
        perror("fork");
        return;
    }

    if (pid == 0)
    {
        execvp(args[0], args);
        perror(args[0]);
        exit(127);
    }

    /* PARENT (shell): command khatam hone ka intezaar ⏳ */
    wait(NULL);
}