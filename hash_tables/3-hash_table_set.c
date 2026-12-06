
#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * create_node - creates a node with copies of its key and value
 * @key: key to copy
 * @value: value to copy
 *
 * Return: pointer to the new node, or NULL on failure
 */
static hash_node_t *create_node(const char *key, const char *value)
{
	hash_node_t *node;

	node = malloc(sizeof(*node));
	if (node == NULL)
		return (NULL);

	node->key = strdup(key);
	if (node->key == NULL)
	{
		free(node);
		return (NULL);
	}

	node->value = strdup(value);
	if (node->value == NULL)
	{
		free(node->key);
		free(node);
		return (NULL);
	}

	node->next = NULL;
	return (node);
}

/**
 * hash_table_set - adds or updates a key/value pair
 * @ht: hash table
 * @key: key to add; cannot be empty
 * @value: value to associate with the key
 *
 * Return: 1 on success, otherwise 0
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *node;
	hash_node_t *entry;
	char *value_copy;

	if (ht == NULL || ht->array == NULL || ht->size == 0 ||
		key == NULL || key[0] == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	node = ht->array[index];

	while (node != NULL)
	{
		if (strcmp(node->key, key) == 0)
		{
			value_copy = strdup(value);
			if (value_copy == NULL)
				return (0);

			free(node->value);
			node->value = value_copy;
			return (1);
		}
		node = node->next;
	}

	entry = create_node(key, value);
	if (entry == NULL)
		return (0);

	entry->next = ht->array[index];
	ht->array[index] = entry;
	return (1);
}
