#include <stdio.h>

int main(void)
{
    char c[3] = {'A', 'B', 'C'};
    int n[3] = {10, 20, 30};
    long l[3] = {100, 200, 300};

    char *pc = c;
    int *pn = n;
    long *pl = l;

    printf("pc = %p\n", (void *)pc);
    printf("pc + 1 = %p\n\n", (void *)(pc + 1));

    printf("pn   = %p\n", (void *)pn);
    printf("pn+1 = %p\n\n", (void *)(pn + 1));

    printf("pl   = %p\n", (void *)pl);
    printf("pl+1 = %p\n", (void *)(pl + 1));
    return 0;
}