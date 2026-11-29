
#include <stdio.h>
#include <stdlib.h>

/**
 * main - demonstrates an invalid write through a null pointer
 * Return: 1 if allocation fails; otherwise the write causes a crash
 */
int main(void)
{
	int *owner;

	owner = malloc(sizeof(*owner));
	if (owner == NULL)
		return (1);

	*owner = 7;
	free(owner);
	owner = NULL;

	printf("about to write through NULL\n");
	fflush(stdout);
	*owner = 99;

	return (0);
}
