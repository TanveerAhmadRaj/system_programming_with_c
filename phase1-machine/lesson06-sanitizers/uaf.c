#include <stdio.h>
#include <stdlib.h>


int main(void)
{
	int *cups = malloc(3 * sizeof(int));
	if (cups ==NULL) return 1;
	cups[0] = 10;
	printf("Before Free : %d\n", cups[0]);
	free(cups);
	cups == NULL;
	return 0;
}
