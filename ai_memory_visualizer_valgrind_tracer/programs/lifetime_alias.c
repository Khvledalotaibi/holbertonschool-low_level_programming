
#include <stdio.h>
#include <stdlib.h>

/**
 * update_heap - updates an allocated integer
 * @heap_value: pointer to the allocated integer
 * Return: Nothing
 */
static void update_heap(int *heap_value)
{
	int local_value = 42;

	*heap_value = local_value;
	printf("inside update_heap: local=%d heap=%d\n",
	       local_value, *heap_value);
}

/**
 * main - demonstrates heap lifetime and pointer aliasing
 * Return: 0 on success, 1 if allocation fails
 */
int main(void)
{
	int *owner;
	int *alias;

	owner = malloc(sizeof(*owner));
	if (owner == NULL)
	{
		fprintf(stderr, "Allocation failed\n");
		return (1);
	}

	*owner = 10;
	alias = owner;
	printf("initial heap value: %d\n", *owner);
	printf("alias sees same value: %d\n", *alias);

	update_heap(owner);
	printf("after return: heap value=%d\n", *owner);

	free(owner);
	owner = NULL;
	printf("owner cleared after free; alias is not accessed\n");

	return (0);
}
