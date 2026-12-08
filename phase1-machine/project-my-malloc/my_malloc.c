#include <stdio.h>
#include <stddef.h>

#define HEAP_SIZE 4096

static char heap[HEAP_SIZE];
static size_t used = 0;
static size_t align16(size_t n)
{
    return ((n + 15) / 16) * 16;
}

void *my_malloc(size_t size)
{
    size_t real_size = align16(size);
    if (used + real_size > HEAP_SIZE)
        return NULL;
    void *room = &heap[used];
    used += real_size;
    return room;
}

int main(void)
{
    char *big = my_malloc(5000);
    if (big == NULL)
    {
        printf("Hotel is full!\n");
    }
    char *a = my_malloc(12);
    char *b = my_malloc(12);
    char *c = my_malloc(100);
    char *d = my_malloc(12);

    int *nums = my_malloc(3 * sizeof(int));
    nums[0] = 10;
    nums[1] = 20;
    nums[2] = 30;
    printf("nums: %d %d %d\n", nums[0], nums[1], nums[2]);

    printf("b - a = %ld\n", (long)(b - a));
    printf("c - b = %ld\n", (long)(c - b));
    printf("d - c = %ld\n", (long)(d - c));
    return 0;
}
