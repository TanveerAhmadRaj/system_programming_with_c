#include <stdio.h>

void recurse(int depth)
{
    int local = depth; // local variable which lives in the stack

    // Todo
    printf("depth %d: &local = %p\n", depth, (void *)&local);

    // Base Case
    if (depth == 5)
        return;

    // recursive case
    recurse(depth + 1);
}

int main()
{
    recurse(0);
    return 0;
}