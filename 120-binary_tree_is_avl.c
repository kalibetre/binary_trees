#include <limits.h>
#include "binary_trees.h"

/**
 * avl_check - checks the AVL properties of a subtree
 * @tree: root of the subtree
 * @lo: every value must be greater than lo
 * @hi: every value must be lower than hi
 * @height: where the height of the subtree is stored (empty tree is 0)
 *
 * Return: 1 if the subtree is a valid AVL tree, 0 otherwise
 */
static int avl_check(const binary_tree_t *tree, long lo, long hi,
		size_t *height)
{
	size_t hl, hr;

	if (tree == NULL)
	{
		*height = 0;
		return (1);
	}
	if (tree->n <= lo || tree->n >= hi)
		return (0);
	if (!avl_check(tree->left, lo, tree->n, &hl) ||
	    !avl_check(tree->right, tree->n, hi, &hr))
		return (0);
	if (hl > hr + 1 || hr > hl + 1)
		return (0);
	*height = 1 + (hl > hr ? hl : hr);
	return (1);
}

/**
 * binary_tree_is_avl - checks if a binary tree is a valid AVL tree
 * @tree: pointer to the root node of the tree to check
 *
 * Return: 1 if tree is a valid AVL tree, 0 otherwise or if tree is NULL
 */
int binary_tree_is_avl(const binary_tree_t *tree)
{
	size_t height;

	if (tree == NULL)
		return (0);
	return (avl_check(tree, (long)INT_MIN - 1, (long)INT_MAX + 1, &height));
}
