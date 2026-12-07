#include <stdio.h>

void show(int *arr, size_t len)
{
    for (size_t i = 0; i < len; i++)
    {
        printf("arr[%zu] = %d\n", i, arr[i]);
    }
}

int main(void)
{
    int n[3] = {10, 20, 30};
    int *p = n;

    printf("sizeof(n) = %zu\n", sizeof(n));
    printf("sizeof(p) = %zu\n", sizeof(p));

    size_t len = sizeof(n) / sizeof(n[0]); /* 12 / 4 = 3 elements */
    printf("len = %zu\n", len);

    show(n, len);
    return 0;
}