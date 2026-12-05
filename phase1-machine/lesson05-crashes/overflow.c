#include <stdio.h>

void pour(int cup)
{
    if (cup > 5)
        return;

    printf("Pouring cup: %d\n", cup);

    pour(cup + 1);
}

int main(void)
{
    pour(1);
    return 0;
}