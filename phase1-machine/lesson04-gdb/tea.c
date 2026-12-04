#include <stdio.h>

int boil_water(int temp)
{
    temp = temp + 80;
    return temp;
}

int make_tea(int cups)
{
    int water = boil_water(20);
    int spoons = cups * 2;
    printf("Water at %d degrees\n", water);
    return spoons;
}

int main(void)
{
    int result = make_tea(3);
    printf("Spoons of tea used: %d\n", result);
    return 0;
}