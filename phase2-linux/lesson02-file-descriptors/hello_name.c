#include <unistd.h>

int main(void)
{
    char buf[100];

    write(1, "Apna naam likho: ", 17);
    ssize_t n = read(0, buf, sizeof(buf));

    write(1, "Assalm 0 Alaikum, ", 19);
    write(1, buf, n);
    return 0;
}