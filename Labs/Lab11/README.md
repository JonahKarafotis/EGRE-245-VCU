# Lab 11

Build and run from this directory:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic main.c bst.c itemType.c -o lab11
./lab11
```

To run from another directory, supply the data file path as the first argument.

`lab11.dat` manually lists 15 positive unique integers followed by `-1`.
The driver inserts values into the BST in file order, then sorts the array
for binary search. `binSearch` follows the lecture's comparison-count return
convention: a positive count when found, or `-1` when absent.

The BST uses the November 9 notes' opaque interface, recursive insertion,
three traversal callbacks, and inorder-successor deletion. Duplicate keys
are ignored with a warning. All node storage is released by `freeBST`.

The driver prints ten random searches and checks every input key, absent
keys, empty-tree operations, duplicate insertion, all deletion cases, and
removal down to an empty tree. Keep assertions enabled to run these checks.
