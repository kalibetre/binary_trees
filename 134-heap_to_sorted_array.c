#include "binary_trees.h"

/**
 * sort_count - counts the nodes of a tree
 * @tree: root of the tree
 *
 * Return: number of nodes
 */
static size_t sort_count(const heap_t *tree)
{
	if (tree == NULL)
		return (0);
	return (1 + sort_count(tree->left) + sort_count(tree->right));
}

/**
 * heap_to_sorted_array - converts a Max Binary Heap to a sorted array
 * @heap: pointer to the root node of the heap to convert
 * @size: address to store the size of the array
 *
 * Description: the heap is freed while it is converted.
 * Return: the array, sorted in descending order, or NULL on failure
 */
int *heap_to_sorted_array(heap_t *heap, size_t *size)
{
	int *array;
	size_t n, i;

	if (size == NULL)
		return (NULL);
	*size = 0;
	n = sort_count(heap);
	if (n == 0)
		return (NULL);
	array = malloc(sizeof(int) * n);
	if (array == NULL)
		return (NULL);
	for (i = 0; i < n; i++)
		array[i] = heap_extract(&heap);
	*size = n;
	return (array);
}
