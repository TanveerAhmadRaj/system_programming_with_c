#include <stdio.h>
#include "my_malloc.h"

int main(void)
{
    char *x = my_malloc(16);
    char *y = my_malloc(16);
    my_free(x);
    my_free(y);

    char *z = my_malloc(40); /* 48 chahiye: merge ke baad fit! */

    printf("z size = %zu\n", my_malloc_size(z));
    printf("z == x?  %s\n", z == x ? "haan ✅ (merge kaam kar gaya)" : "nahi ❌");

    return 0;
}