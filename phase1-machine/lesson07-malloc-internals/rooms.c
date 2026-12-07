#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	char *a = malloc(12);  // room: 8 + 12 = 20  → 32
	char *b = malloc(12);  // room: 8 + 12 = 20  → 32
	char *c = malloc(100); // room: 8 + 100 = 108 → 112
	char *d = malloc(12);  // ye sirf c ka size napne ke liye

	printf("a = %p\n", (void *)a);
	printf("b = %p\n", (void *)b);
	printf("c = %p\n", (void *)c);
	printf("d = %p\n", (void *)d);

	printf("b - a = %ld bytes\n", (long)(b - a));
	printf("c - b = %ld bytes\n", (long)(c - b));
	printf("d - c = %ld bytes\n", (long)(d - c));

	/* malloc ke chhupe hue notes: har address se 8 bytes peeche */
	long *note_a = (long *)a - 1;
	long *note_c = (long *)c - 1;
	printf("a ka note = %ld\n", *note_a);
	printf("c ka note = %ld\n", *note_c);

	free(a);
	free(b);
	free(c);
	free(d);
	return 0;
}