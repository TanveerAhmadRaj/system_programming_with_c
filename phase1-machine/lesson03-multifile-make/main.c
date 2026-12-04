#include <stdio.h>
#include "mathutils.h"

int main(void)
{
    printf("add(3, 4)     = %d\n", add(3, 4));
    printf("factorial(5)  = %d\n", factorial(5));
    printf("calls counted = %d\n", call_count);
    return 0;
}