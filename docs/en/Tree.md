# Tree — Binary Search Tree

[Português](../Arvore.md) | **English**

## Overview

Implementation of a **Binary Search Tree (BST)** in C. For each node:

- values smaller than the node are stored in the left subtree;
- values greater than the node are stored in the right subtree.

This property allows efficient search, insertion, and traversal when the tree is reasonably balanced.

---

## Main operations

- create nodes;
- insert values;
- search for values;
- traverse the tree in order;
- free the allocated memory;
- inspect theoretical concepts such as AVL and Red-Black trees.

---

## Complexity summary

| Operation | Average case | Worst case |
|-----------|--------------|------------|
| Search | O(log n) | O(n) |
| Insert | O(log n) | O(n) |
| Traversal | O(n) | O(n) |

The worst case occurs when the tree becomes highly unbalanced, similar to a linked list.

---

## Notes

The BST node (`No`) is public to teach recursive representation and preserve compatibility. Prefer public operations over editing child pointers. Start with a null root, store the returned root after insertion, and free the nodes with `arvore_destruir`. Existing insertion returns the original root on allocation failure in a nonempty tree, without a separate status. See the [ADT design policy](./TAD.md).

The repository also implements [AVL trees](./AVL.md) using an opaque node type. Red-Black trees are discussed conceptually.

---

Back to the [documentation index](./README.md).
