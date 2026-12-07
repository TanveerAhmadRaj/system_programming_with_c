# Lesson 08: Pointers Deep Dive

## What is a pointer?
**A pointer = an address** (the address of a house 🏠).
```c
int tea = 5;
int *p = &tea;    // & = "address of"
*p                // * = "go to that address" → 5
```

## Pointer arithmetic: +1 = one whole element
```
pc   = ...b95   pc+1 = ...b96   → char: 1 byte
pn   = ...b64   pn+1 = ...b68   → int:  4 bytes
pl   = ...b70   pl+1 = ...b78   → long: 8 bytes
```
**`p + i` = address + i × sizeof(type)**
- `pl + 2` = b70 + 16 (0x10) = **b80**, `pn + 2` = b64 + 8 = **b6c** (hex: 9, a, b, c, d, e, f)
- This way `p + 1` always lands on the NEXT element, never in the middle of one
- Lesson 7's `(long *)a - 1` = one long back = 8 bytes back (`(char *)a - 1` would be only 1 byte)

## void * = a pointer with no type 📦
"I know the address, but not what type of data is there."
- `printf("%p", (void *)p)`: `%p` wants a `void *`; it only needs the address
- `malloc` returns `void *` → works for any type: `int *cups = malloc(12);`
- Can't do `*p` or `p + 1` on a `void *` (size unknown) → cast it first: `int *ip = (int *)p;`
- `(type)value` is called a **cast**: "treat this value as this type"

## Arrays and pointers
- An array's name = the address of its first element: `int *p = n;` = `int *p = &n[0];`
- **`n[2]` ≡ `*(n + 2)`**: `[ ]` is just a shortcut for pointer arithmetic
- So `p[2]` works on any pointer (like `cups[0]` on malloc memory in Lesson 6)
- Fun proof: `2[n]` = `*(2 + n)` = `*(n + 2)` = 30 😄 (never write this in real code!)
```
   n         n+1       n+2
┌─────────┬─────────┬─────────┐
│   10    │   20    │   30    │
└─────────┴─────────┴─────────┘
  n[0]      n[1]      n[2]
```

## The big difference: sizeof
```
sizeof(n)   = 12   ← real array (3 × 4 bytes): the whole street 🏘️
sizeof(p)   = 8    ← pointer: just a slip of paper with an address 📝
sizeof(arr) = 8    ← inside a function!
```
- Every pointer is 8 bytes on 64-bit, no matter what it points to
- **Array decay:** passing an array to a function sends only its ADDRESS.
  `void show(int arr[])` is exactly `void show(int *arr)`
- Compiler warned: `'sizeof' on array function parameter 'arr' will return size of 'int *'`
- Why: copying a huge array on every call would be slow and could overflow the 8 MB stack

### So functions need the length separately
```c
void show(int *arr, size_t len) {
    for (size_t i = 0; i < len; i++)
        printf("arr[%zu] = %d\n", i, arr[i]);
}

size_t len = sizeof(n) / sizeof(n[0]);   // 12 / 4 = 3 elements
show(n, len);
```
- This (address, length) pattern is everywhere in Linux: `read(fd, buffer, count)`

### My bug
`int len = sizeof(n);` → 12 (bytes, not elements!) → the loop ran 12 times →
read past the array → printed stack garbage (961339648, ...) with **no crash**.
Same sneaky bug as Lesson 6, but on the stack → ASan calls it `stack-buffer-overflow`.

## printf formats must match the type
`printf` is blind: it uses the format to decide how many bytes to read.
| Type | Format |
|---|---|
| int | `%d` |
| long | `%ld` |
| size_t | **`%zu`** (z = size_t size, u = unsigned) |
| char | `%c` |
| string | `%s` |
| pointer | `%p` (with `(void *)`) |
| hex | `%x` / `%lx` |
`sizeof` returns `size_t` (8 bytes, unsigned) → print it with `%zu`. `-Wall` catches mismatches.

## swap: changing the caller's variables
```c
void swap(int x, int y) { ... }       // ❌ gets COPIES → main's a, b unchanged
void swap(int *x, int *y) {           // ✅ gets ADDRESSES
    int temp = *x;
    *x = *y;
    *y = temp;
}
swap(&a, &b);
```
- C always passes **copies** (pass by value) 📄 like giving someone a photocopy
- Passing `&a` sends a copy of the **address**, and a copied key still opens the same house 🔑
- So technically C has no "call by reference": it's **pass by value, where the value is an address**
- That's why `scanf("%d", &n)` needs `&`: it must change my variable

## My summary (in my own words)
- 
