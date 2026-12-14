#include "binary_trees.h"

/**
 * heap_count - counts the nodes of a tree
 * @tree: root of the tree
 *
 * Return: number of nodes
 */
static size_t heap_count(const binary_tree_t *tree)
{
	if (tree == NULL)
		return (0);
	return (1 + heap_count(tree->left) + heap_count(tree->right));
}

/**
 * heap_check - checks completeness and the max heap order of a subtree
 * @tree: root of the subtree
 * @index: level-order index of the subtree root (root is 0)
 * @count: number of nodes in the whole tree
 *
 * Return: 1 if the subtree is valid, 0 otherwise
 */
static int heap_check(const binary_tree_t *tree, size_t index, size_t count)
{
	if (tree == NULL)
		return (1);
	if (index >= count)
		return (0);
	if (tree->left != NULL && tree->left->n > tree->n)
		return (0);
	if (tree->right != NULL && tree->right->n > tree->n)
		return (0);
	return (heap_check(tree->left, 2 * index + 1, count) &&
		heap_check(tree->right, 2 * index + 2, count));
}

/**
 * binary_tree_is_heap - checks if a binary tree is a valid Max Binary Heap
 * @tree: pointer to the root node of the tree to check
 *
 * Return: 1 if tree is a valid Max Binary Heap, 0 otherwise or if NULL
 */
int binary_tree_is_heap(const binary_tree_t *tree)
{
	if (tree == NULL)
		return (0);
	return (heap_check(tree, 0, heap_count(tree)));
}
