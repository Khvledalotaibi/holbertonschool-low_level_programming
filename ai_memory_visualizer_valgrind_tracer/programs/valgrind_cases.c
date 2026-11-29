
#include <stdio.h>
#include <stdlib.h>

/**
 * lose_block - allocates a block and loses its pointer
 * Return: Nothing
 */
static void lose_block(void)
{
	char *lost;

	lost = malloc(8);
	if (lost == NULL)
		return;

	lost[0] = 'L';
	lost = NULL;
}

/**
 * main - demonstrates memory errors for Memcheck analysis
 * Return: 0 on success, 1 if an allocation fails
 */
int main(void)
{
	int *uninitialized;
	int *released;
	char *small;

	uninitialized = malloc(sizeof(*uninitialized));
	released = malloc(sizeof(*released));
	small = malloc(4);
	if (uninitialized == NULL || released == NULL || small == NULL)
	{
		free(uninitialized);
		free(released);
		free(small);
		return (1);
	}

	printf("uninitialized value: %d\n", *uninitialized);

	*released = 17;
	free(released);
	printf("read after free: %d\n", *released);

	small[4] = 'X';
	free(small);
	free(uninitialized);
	lose_block();

	return (0);
}
