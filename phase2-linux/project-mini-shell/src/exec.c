#include <stdio.h>
#include <stdlib.h>   /* exit */
#include <unistd.h>   /* fork, execvp */
#include <sys/wait.h> /* wait */
#include "shell.h"

int run_command(char **args)
{
    pid_t pid = fork();

    if (pid == -1)
    {
        perror("fork");
        return 1;
    }

    if (pid == 0)
    {
        execvp(args[0], args);
        perror(args[0]);
        exit(127); /* command not found */
    }

    int status;
    wait(&status); /* NAYA: nateeja bhi lo */

    if (WIFEXITED(status)) /* normal khatam */
        return WEXITSTATUS(status);

    if (WIFSIGNALED(status))
    { /* zabardasti maara gaya */
        printf("Killed by signal %d\n", WTERMSIG(status));
        return 128 + WTERMSIG(status); /* bash ka rivaaj */
    }

    return 1;
}