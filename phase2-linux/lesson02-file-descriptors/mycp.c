#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
        return 1;
    }

    int in = open(argv[1], O_RDONLY); /* parhne wali file */
    if (in == -1)
    {
        perror(argv[1]);
        return 1;
    }

    int out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644); /* likhne wali file */
    if (out == -1)
    {
        perror(argv[2]);
        close(in); /* pehli chaabi bhi wapas! */
        return 1;
    }

    char buf[64];
    ssize_t n;
    while ((n = read(in, buf, sizeof(buf))) > 0)
        write(out, buf, n); /* screen nahi, file mein */

    close(in);
    close(out);
    return 0;
}