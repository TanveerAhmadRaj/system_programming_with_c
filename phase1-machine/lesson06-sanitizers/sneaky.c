#include <stdio.h>
#include <stdlib.h>

int main(void)
{

    int *cups = malloc(3 * sizeof(int));

    if (cups == NULL)
        return 1;

    for (int i = 0; i < 3; i++)
    {
        cups[i] = i * 10;
    }

    printf("Last cup: %d\n", cups[2]);
    free(cups);

    return 0;
}