#include <stdio.h>
#include "my_malloc.h"

int main(void)
{
    char *big = my_malloc(100); /* 112 ka room */
    my_free(big);

    char *tiny = my_malloc(1);    /* 16 chahiye → 112 ko kaato */
    char *second = my_malloc(20); /* 32 chahiye → bache hue 80 mein se */

    printf("tiny size   = %zu\n", my_malloc_size(tiny));
    printf("second size = %zu\n", my_malloc_size(second));
    printf("tiny == big?        %s\n", tiny == big ? "haan ✅" : "nahi");
    printf("second - tiny = %ld\n", (long)(second - tiny));

    return 0;
}