#include <stdio.h>
#include "my_malloc.h"

int main(void)
{
    char *a = my_malloc(12);
    printf("a = %p\n", (void *)a);

    my_free(a);

    char *b = my_malloc(12);
    printf("b = %p\n", (void *)b);

    if (a == b)
        printf("Room dobara mila! ✅\n");

    return 0;
}