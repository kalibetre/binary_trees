#include "binary_trees.h"

/**
 * ins_count - counts the nodes of a tree
 * @tree: root of the tree
 *
 * Return: number of nodes
 */
static size_t ins_count(const heap_t *tree)
{
	if (tree == NULL)
		return (0);
	return (1 + ins_count(tree->left) + ins_count(tree->right));
}

/**
 * ins_node_at - finds the node at a level-order position
 * @root: root of the heap
 * @pos: position, the root is 1
 *
 * Return: the node at that position
 */
static heap_t *ins_node_at(heap_t *root, size_t pos)
{
	size_t bit = 1;

	while (bit * 2 <= pos)
		bit *= 2;
	for (bit /= 2; bit > 0; bit /= 2)
		root = (pos & bit) ? root->right : root->left;
	return (root);
}

/**
 * heap_insert - inserts a value in a Max Binary Heap
 * @root: double pointer to the root node of the Heap
 * @value: the value to store in the node to be inserted
 *
 * Return: pointer to the node holding the inserted value, or NULL
 */
heap_t *heap_insert(heap_t **root, int value)
{
	heap_t *parent, *node;
	size_t pos;
	int tmp;

	if (root == NULL)
		return (NULL);
	if (*root == NULL)
	{
		*root = binary_tree_node(NULL, value);
		return (*root);
	}
	pos = ins_count(*root) + 1;
	parent = ins_node_at(*root, pos / 2);
	node = binary_tree_node(parent, value);
	if (node == NULL)
		return (NULL);
	if (pos % 2 == 0)
		parent->left = node;
	else
		parent->right = node;
	while (node->parent != NULL && node->n > node->parent->n)
	{
		tmp = node->n;
		node->n = node->parent->n;
		node->parent->n = tmp;
		node = node->parent;
	}
	return (node);
}
