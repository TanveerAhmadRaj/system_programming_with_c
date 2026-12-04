#include <stdio.h>

#define GREETING "Assalam o Alaikum"
#define SQUARE(x) ((x) * (x))

// adds two numbers
int add(int a, int b)
{
    return a + b;
}

int main(void)
{
    int result = add(3, 4);
    printf("%s! 3 + 4 = %d, squared = %d\n", GREETING, result, SQUARE(result));
    return 0;
}