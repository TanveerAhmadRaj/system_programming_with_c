#include <stdio.h>

int total_sugar(int cups)
{
    int sugar = 0;
    for (int i = 0; i < cups; i++)
    {
        sugar = sugar + 2;
    }
    return sugar;
}

int main(void)
{
    int cups = 3;
    int sugar = total_sugar(cups);
    printf("For %d cups, use %d spoons of sugar\n", cups, sugar);
    return 0;
}
