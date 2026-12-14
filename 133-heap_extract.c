#include "binary_trees.h"

/**
 * ext_count - counts the nodes of a tree
 * @tree: root of the tree
 *
 * Return: number of nodes
 */
static size_t ext_count(const heap_t *tree)
{
	if (tree == NULL)
		return (0);
	return (1 + ext_count(tree->left) + ext_count(tree->right));
}

/**
 * ext_node_at - finds the node at a level-order position
 * @root: root of the heap
 * @pos: position, the root is 1
 *
 * Return: the node at that position
 */
static heap_t *ext_node_at(heap_t *root, size_t pos)
{
	size_t bit = 1;

	while (bit * 2 <= pos)
		bit *= 2;
	for (bit /= 2; bit > 0; bit /= 2)
		root = (pos & bit) ? root->right : root->left;
	return (root);
}

/**
 * ext_sift_down - moves a value down until the max heap order holds
 * @node: node holding the value to move
 */
static void ext_sift_down(heap_t *node)
{
	heap_t *big;
	int tmp;

	while (node->left != NULL)
	{
		big = node->left;
		if (node->right != NULL && node->right->n > big->n)
			big = node->right;
		if (big->n <= node->n)
			return;
		tmp = node->n;
		node->n = big->n;
		big->n = tmp;
		node = big;
	}
}

/**
 * heap_extract - extracts the root node of a Max Binary Heap
 * @root: double pointer to the root node of the heap
 *
 * Return: the value stored in the root node, or 0 on failure
 */
int heap_extract(heap_t **root)
{
	heap_t *last;
	size_t count;
	int value;

	if (root == NULL || *root == NULL)
		return (0);
	value = (*root)->n;
	count = ext_count(*root);
	if (count == 1)
	{
		free(*root);
		*root = NULL;
		return (value);
	}
	last = ext_node_at(*root, count);
	(*root)->n = last->n;
	if (last->parent->right == last)
		last->parent->right = NULL;
	else
		last->parent->left = NULL;
	free(last);
	ext_sift_down(*root);
	return (value);
}
