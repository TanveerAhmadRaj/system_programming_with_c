#include <stdio.h>
#include <stdlib.h>

int global_init = 42;        // .data
int bg_array[1000000] = {1}; //.bss
int global_uninit;           // .bss
const char *msg = "hello";   // pointer in .data, "hello" in .rodata

void func(void) {} // .text

int main(void)
{
    int local = 5;                   // stack
    static int static_local = 7;     // .data
    int *heap = malloc(sizeof(int)); // heap

    printf("text    (func)         : %p\n", (void *)func);
    printf("rodata  (\"hello\")      : %p\n", (void *)msg);
    printf("data    (global_init)  : %p\n", (void *)&global_init);
    printf("data    (static_local) : %p\n", (void *)&static_local);
    printf("bss     (global_uninit): %p\n", (void *)&global_uninit);
    printf("heap    (malloc)       : %p\n", (void *)heap);
    printf("stack   (local)        : %p\n", (void *)&local);

    (void)local;
    free(heap);
    return 0;
}