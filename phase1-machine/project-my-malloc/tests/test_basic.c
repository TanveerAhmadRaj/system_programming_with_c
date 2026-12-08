#include <stdio.h>
#include "my_malloc.h"

int main(void)
{
    char *a = my_malloc(12);
    char *b = my_malloc(12);
    char *c = my_malloc(100);
    char *d = my_malloc(12);

    printf("b - a = %ld\n", (long)(b - a));
    printf("c - b = %ld\n", (long)(c - b));
    printf("d - c = %ld\n", (long)(d - c));

    printf("a ka size = %zu\n", my_malloc_size(a));
    printf("c ka size = %zu\n", my_malloc_size(c));

    char *big = my_malloc(5000);
    if (big == NULL)
        printf("Hotel full: NULL mila ✅\n");

    return 0;
}