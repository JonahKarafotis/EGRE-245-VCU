#ifndef BST_H
#define BST_H
#include <stdbool.h>
#include "itemType.h"

typedef struct bstType *bst;
bst createBST(void);
void freeBST(bst tree);
void insertItem(bst tree, itemType item);
void removeItem(bst tree, itemType item);
bool contains(bst tree, itemType item);
void preorder(bst tree, void (*f)(itemType));
void inorder(bst tree, void (*f)(itemType));
void postorder(bst tree, void (*f)(itemType));
int size(bst tree);
bool isEmpty(bst tree);
#endif
