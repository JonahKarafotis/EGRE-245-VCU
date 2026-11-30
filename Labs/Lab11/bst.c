#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

struct node {
    itemType data;
    struct node *left, *right;
};
struct bstType { struct node *root; };

// Allocate memory for a new object, exiting if allocation fails
static void *allocate(size_t bytes) {
    void *p = malloc(bytes);
    if (p == NULL) {
        fprintf(stderr, "Unable to allocate BST storage.\n");
        exit(EXIT_FAILURE);
    }
    return p;
}

// Create a new empty binary search tree
bst createBST(void) {
    bst tree = allocate(sizeof *tree);
    tree->root = NULL;
    return tree;
}

// Insert a given item into the tree, if not already present
static struct node *insertNode(struct node *t, itemType item) {
    if (t == NULL) {
        t = allocate(sizeof *t);
        t->data = item;
        t->left = t->right = NULL;
    } else if (itemcmp(item, t->data) < 0) {
        t->left = insertNode(t->left, item);
    } else if (itemcmp(item, t->data) > 0) {
        t->right = insertNode(t->right, item);
    } else {
        printf("Warning: duplicate item '%s' ignored\n", toItemString(item));
    }
    return t;
}

// Insert a given item into the tree, if not already present
void insertItem(bst tree, itemType item) {
    tree->root = insertNode(tree->root, item);
}

// Find the minimum node in the tree
static struct node *findMin(struct node *t) {
    // The minimum node is the leftmost node in the tree
    return t->left == NULL ? t : findMin(t->left);
}

// Remove the minimum node from the tree and return the new root
static struct node *removeMin(struct node *t) {
    if (t->left != NULL) {
        t->left = removeMin(t->left);
    } else {
        struct node *old = t;
        t = t->right;
        free(old);
    }
    return t;
}

// Remove a given item from the tree, if present
static struct node *removeNode(struct node *t, itemType item) {
    if (t == NULL) {
        printf("Warning: item '%s' not found\n", toItemString(item));
    } else if (itemcmp(item, t->data) < 0) {
        t->left = removeNode(t->left, item);
    } else if (itemcmp(item, t->data) > 0) {
        t->right = removeNode(t->right, item);
    } else if (t->left != NULL && t->right != NULL) {
        /* Replace by the inorder successor, then repair its old link. */
        t->data = findMin(t->right)->data;
        t->right = removeMin(t->right);
    } else {
        /* A leaf becomes NULL; a one-child node becomes its child. */
        struct node *old = t;
        t = t->left != NULL ? t->left : t->right;
        free(old);
    }
    return t;
}

// Remove a given item from the tree, if present
void removeItem(bst tree, itemType item) {
    tree->root = removeNode(tree->root, item);
}

// determine whether the tree contains a given item
bool contains(bst tree, itemType item) {
    struct node *t = tree->root;
    while (t != NULL) {
        int cmp = itemcmp(item, t->data);
        if (cmp == 0) return true;
        t = cmp < 0 ? t->left : t->right;
    }
    return false;
}

// Helper functions for tree manipulation and traversal
static void preOrder(struct node *t, void (*f)(itemType)) {
    if (t != NULL) { f(t->data); preOrder(t->left, f); preOrder(t->right, f); }
}

static void inOrder(struct node *t, void (*f)(itemType)) {
    if (t != NULL) { inOrder(t->left, f); f(t->data); inOrder(t->right, f); }
}

static void postOrder(struct node *t, void (*f)(itemType)) {
    if (t != NULL) { postOrder(t->left, f); postOrder(t->right, f); f(t->data); }
}

void preorder(bst tree, void (*f)(itemType)) { preOrder(tree->root, f); }

void inorder(bst tree, void (*f)(itemType)) { inOrder(tree->root, f); }

void postorder(bst tree, void (*f)(itemType)) { postOrder(tree->root, f); }

static int countNodes(struct node *t) {
    return t == NULL ? 0 : 1 + countNodes(t->left) + countNodes(t->right);
}

int size(bst tree) { return countNodes(tree->root); }

bool isEmpty(bst tree) { return tree->root == NULL; }

static void freeNodes(struct node *t) {
    if (t != NULL) {
        freeNodes(t->left);
        freeNodes(t->right);
        freeItemType(t->data);
        free(t);
    }
}

void freeBST(bst tree) {
    if (tree != NULL) { freeNodes(tree->root); free(tree); }
}
