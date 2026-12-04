#include <stdio.h>

int add_milk(int *cup)
{
    if (cup == NULL)
        return -1; // ❌ error: tell the caller something went wrong
    *cup += 1;
    return 0; // ✅ success
}

int main(void)
{
    int tea = 5;
    int *my_cup = &tea;
    add_milk(my_cup);

    printf("Tea level: %d\n", tea);

    int *empty_cup = NULL;
    add_milk(empty_cup);
    printf("The program finishes safely!\n");
}