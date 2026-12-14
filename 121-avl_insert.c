#include "binary_trees.h"

/**
 * avl_rotate - rotates a subtree and attaches it back to its parent
 * @root: double pointer to the root of the whole tree
 * @node: root of the subtree to rotate
 * @left: rotate left when not 0, rotate right otherwise
 *
 * Return: the new root of the subtree
 */
static avl_t *avl_rotate(avl_t **root, avl_t *node, int left)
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
 * avl_rebalance - restores the AVL balance from a node up to the root
 * @root: double pointer to the root of the whole tree
 * @node: first node to check
 */
static void avl_rebalance(avl_t **root, avl_t *node)
{
	int b;

	while (node != NULL)
	{
		b = binary_tree_balance(node);
		if (b > 1)
		{
			if (binary_tree_balance(node->left) < 0)
				avl_rotate(root, node->left, 1);
			node = avl_rotate(root, node, 0);
		}
		else if (b < -1)
		{
			if (binary_tree_balance(node->right) > 0)
				avl_rotate(root, node->right, 0);
			node = avl_rotate(root, node, 1);
		}
		node = node->parent;
	}
}

/**
 * avl_insert - inserts a value in an AVL tree
 * @tree: double pointer to the root node of the AVL tree
 * @value: the value to store in the node to be inserted
 *
 * Return: pointer to the created node, or NULL on failure or if the
 * value is already in the tree
 */
avl_t *avl_insert(avl_t **tree, int value)
{
	avl_t *cur, *parent = NULL, *node;

	if (tree == NULL)
		return (NULL);
	cur = *tree;
	while (cur != NULL)
	{
		if (value == cur->n)
			return (NULL);
		parent = cur;
		cur = value < cur->n ? cur->left : cur->right;
	}
	node = binary_tree_node(parent, value);
	if (node == NULL)
		return (NULL);
	if (parent == NULL)
		*tree = node;
	else if (value < parent->n)
		parent->left = node;
	else
		parent->right = node;
	avl_rebalance(tree, parent);
	return (node);
}
