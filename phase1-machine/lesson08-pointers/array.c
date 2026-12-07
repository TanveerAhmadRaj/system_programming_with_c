#include <stdio.h>

int main(void)
{
    int n[3] = {10, 20, 30};
    int *p = n;
    printf("n[2]     = %d\n", n[2]);
    printf("*(n + 2) = %d\n", *(n + 2));
    printf("p[2]     = %d\n", p[2]);
    printf("*(p + 2) = %d\n", *(p + 2));
    return 0;
}