#include "binary_trees.h"

/**
 * rm_rotate - rotates a subtree and attaches it back to its parent
 * @root: double pointer to the root of the whole tree
 * @node: root of the subtree to rotate
 * @left: rotate left when not 0, rotate right otherwise
 *
 * Return: the new root of the subtree
 */
static avl_t *rm_rotate(avl_t **root, avl_t *node, int left)
{
	avl_t *parent = node->parent, *top;

	if (left)
		top = binary_tree_rotate_left(node);
	else
		top = binary_tree_rotate_right(node);
	top->parent = parent;
	if (parent == NULL)
		*root = top;
	else if (parent->left == node)
		parent->left = top;
	else
		parent->right = top;
	return (top);
}

/**
 * rm_rebalance - restores the AVL balance from a node up to the root
 * @root: double pointer to the root of the whole tree
 * @node: first node to check
 */
static void rm_rebalance(avl_t **root, avl_t *node)
{
	int b;

	while (node != NULL)
	{
		b = binary_tree_balance(node);
		if (b > 1)
		{
			if (binary_tree_balance(node->left) < 0)
				rm_rotate(root, node->left, 1);
			node = rm_rotate(root, node, 0);
		}
		else if (b < -1)
		{
			if (binary_tree_balance(node->right) > 0)
				rm_rotate(root, node->right, 0);
			node = rm_rotate(root, node, 1);
		}
		node = node->parent;
	}
}

/**
 * avl_remove - removes a node from an AVL tree
 * @root: pointer to the root node of the tree
 * @value: the value to remove in the tree
 *
 * Description: a node with two children is replaced by its first
 * in-order successor. The tree is rebalanced after the removal.
 * Return: pointer to the new root node of the tree
 */
avl_t *avl_remove(avl_t *root, int value)
{
	avl_t *node = root, *child, *parent;

	while (node != NULL && node->n != value)
		node = value < node->n ? node->left : node->right;
	if (node == NULL)
		return (root);
	if (node->left != NULL && node->right != NULL)
	{
		child = node->right;
		while (child->left != NULL)
			child = child->left;
		node->n = child->n;
		node = child;
	}
	child = node->left != NULL ? node->left : node->right;
	parent = node->parent;
	if (child != NULL)
		child->parent = parent;
	if (parent == NULL)
		root = child;
	else if (parent->left == node)
		parent->left = child;
	else
		parent->right = child;
	free(node);
	rm_rebalance(&root, parent);
	return (root);
}
