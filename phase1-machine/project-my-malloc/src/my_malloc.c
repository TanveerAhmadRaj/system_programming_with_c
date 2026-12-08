#include "my_malloc.h"

#define HEAP_SIZE 4096

/* ------------ Private things will be wrapped up by static-----------*/
typedef struct header
{
    size_t size;
    int is_free;
} header_t;

_Alignas(16) static char heap[HEAP_SIZE];
static size_t used = 0;

static size_t align16(size_t n) { return ((n + 15) / 16) * 16; }
void *my_malloc(size_t size)
{
    size_t real_size = align16(size);

    /* pehle purane rooms mein khaali room dhoondo (first fit) */
    size_t offset = 0;
    while (offset < used)
    {
        header_t *h = (header_t *)&heap[offset];

        if (h->is_free && h->size >= real_size)
        {

            /* NAYA: room bohat bara hai? to kaat do */
            if (h->size >= real_size + sizeof(header_t) + 16)
            {
                header_t *rest = (header_t *)((char *)(h + 1) + real_size);
                rest->size = h->size - real_size - sizeof(header_t);
                rest->is_free = 1;   /* baaqi hissa khaali */
                h->size = real_size; /* hamara room ab chhota */
            }

            h->is_free = 0;
            return (void *)(h + 1);
        }

        offset = offset + sizeof(header_t) + h->size;
    }

    /* koi khaali room nahi mila: naya room banao */
    size_t total = sizeof(header_t) + real_size;

    if (used + total > HEAP_SIZE)
        return NULL;

    header_t *h = (header_t *)&heap[used];
    h->size = real_size;
    h->is_free = 0;

    used = used + total;

    return (void *)(h + 1);
}

size_t my_malloc_size(void *ptr)

{
    header_t *h = (header_t *)ptr - 1;
    return h->size;
}
void my_free(void *ptr)
{
    if (ptr == NULL)
        return;

    header_t *h = (header_t *)ptr - 1; /* ek note peeche */
    h->is_free = 1;                    /* room khaali */
}