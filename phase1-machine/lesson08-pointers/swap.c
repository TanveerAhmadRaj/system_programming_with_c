#include <stdio.h>

void swap(int x, int y)
{
    int temp = x;
    x = y;
    y = temp;
    printf("Swap k ander: x = %d, y = %d\n", x, y);
}

int main(void)
{
    int a = 1;
    int b = 2;
    swap(a, b);
    printf("main mein: a = %d, b = %d\n", a, b);
    return 0;
}