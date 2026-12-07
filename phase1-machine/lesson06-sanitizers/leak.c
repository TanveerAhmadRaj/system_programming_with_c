#include <stdio.h>
#include <stdlib.h>

int *make_cups(int n)
{
    int *cups = malloc(n * sizeof(int));
    if (cups == NULL)
        return NULL;
    for (int i = 0; i < n; i++)
    {
        cups[i] = i;
    }
    return cups;
}

int main(void)

{

    for (int order = 1; order <= 3; order++)
    {
        int *cups = make_cups(5);
        if (cups == NULL)
            return 1;
        printf("Order %d ready, last cup: %d\n", order, cups[4]);
        free(cups);
    }

    return 0;
}