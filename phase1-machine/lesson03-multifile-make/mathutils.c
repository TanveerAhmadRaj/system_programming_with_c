#include "mathutils.h"

int call_count = 0;

static void count_call(void)
{
    call_count++;
}

int add(int a, int b)
{
    count_call();
    return a + b;
}
int factorial(int n)
{
    count_call();
    if (n <= 1)
        return 1;
    return n * factorial(n - 1);
}