#include <stddef.h>

#include "hash_tables.h"

/**
 * key_index - gets the index of a key in the hash table array
 * @key: key to get the index for
 * @size: size of the hash table array
 *
 * Return: the index, or 0 if size is zero or key is NULL
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	if (key == NULL || size == 0)
		return (0);

	return (hash_djb2(key) % size);
}
