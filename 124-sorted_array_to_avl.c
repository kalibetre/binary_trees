#include "binary_trees.h"

/**
 * build_avl - builds a balanced subtree from part of a sorted array
 * @array: the sorted array
 * @lo: index of the first element of the part
 * @hi: index of the last element of the part
 * @parent: parent of the subtree root
 * @ok: set to 0 if an allocation fails
 *
 * Return: root of the subtree, or NULL if the part is empty
 */
static avl_t *build_avl(int *array, long lo, long hi, avl_t *parent,
		int *ok)
{
	long mid;
	avl_t *node;

	if (lo > hi || !*ok)
		return (NULL);
	mid = (lo + hi) / 2;
	node = binary_tree_node(parent, array[mid]);
	if (node == NULL)
	{
		*ok = 0;
		return (NULL);
	}
	node->left = build_avl(array, lo, mid - 1, node, ok);
	node->right = build_avl(array, mid + 1, hi, node, ok);
	return (node);
}

/**
 * sorted_array_to_avl - builds an AVL tree from a sorted array
 * @array: pointer to the first element of the array to be converted
 * @size: number of elements in the array
 *
 * Return: pointer to the root node of the created AVL tree, or NULL
 */
avl_t *sorted_array_to_avl(int *array, size_t size)
{
	avl_t *root, *parent;
	int ok = 1;

	if (array == NULL || size == 0)
		return (NULL);
	root = build_avl(array, 0, (long)size - 1, NULL, &ok);
	while (!ok && root != NULL)
	{
		if (root->left != NULL)
			root = root->left;
		else if (root->right != NULL)
			root = root->right;
		else
		{
			parent = root->parent;
			if (parent != NULL && parent->left == root)
				parent->left = NULL;
			else if (parent != NULL)
				parent->right = NULL;
			free(root);
			root = parent;
		}
	}
	return (root);
}
