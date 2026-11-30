#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "bst.h"

#define MAX_VALUES 99


int binSearch(int a[], int n, int key) {
    int low = 0, high = n - 1, compares = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        ++compares;
        if (a[mid] == key) return compares;
        ++compares;
        if (a[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// Insertion sort for an array of integers
static void sort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int value = a[i], j = i;
        while (j > 0 && a[j - 1] > value) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = value;
    }
}

// logic to read data from a file, ensuring that the data is valid
static int readData(const char *path, int a[]) {
    FILE *file = fopen(path, "r");
    if (file == NULL) { perror(path); return -1; }
    int n = 0, value, result;
    while ((result = fscanf(file, "%d", &value)) == 1 && value != -1) {
        if (value <= 0 || n == MAX_VALUES) {
            fprintf(stderr, "Data must contain fewer than 100 positive unique integers.\n");
            fclose(file);
            return -1;
        }
        for (int i = 0; i < n; ++i) {
            if (a[i] == value) {
                fprintf(stderr, "Duplicate data value: %d\n", value);
                fclose(file);
                return -1;
            }
        }
        a[n++] = value;
    }
    fclose(file);
    if (result != 1 || value != -1 || n == 0) {
        fprintf(stderr, "Data must be nonempty and terminated by -1.\n");
        return -1;
    }
    return n;
}

static void printItem(itemType item) { printf("%d ", item); }

static void showTree(bst tree) {
    printf("Preorder:  "); preorder(tree, printItem); putchar('\n');
    printf("Inorder:   "); inorder(tree, printItem); putchar('\n');
    printf("Postorder: "); postorder(tree, printItem); putchar('\n');
    printf("Size: %d; empty: %s\n", size(tree), isEmpty(tree) ? "yes" : "no");
}

static void testRemoval(void) {
    int values[] = {7, 2, 12, 1, 5, 3, 9, 10, 15};
    int removals[] = {1, 5, 7, 2, 3, 9, 10, 12, 15};
    bst tree = createBST();
    assert(isEmpty(tree));
    assert(!contains(tree, 7));
    preorder(tree, printItem); inorder(tree, printItem); postorder(tree, printItem);
    removeItem(tree, 99); /* Missing key in an empty tree. */
    for (int i = 0; i < 9; ++i) insertItem(tree, values[i]);
    insertItem(tree, 7);
    assert(size(tree) == 9);
    removeItem(tree, 99);
    assert(size(tree) == 9);
    for (int i = 0; i < 9; ++i) {
        removeItem(tree, removals[i]);
        assert(!contains(tree, removals[i]));
        assert(size(tree) == 8 - i);
        for (int j = i + 1; j < 9; ++j) assert(contains(tree, removals[j]));
        printf("After removing %d: ", removals[i]);
        inorder(tree, printItem); putchar('\n');
    }
    assert(isEmpty(tree));
    freeBST(tree);
}

int main(int argc, char *argv[]) {
    // Read data from a file or use default data, then build a binary search tree
    int data[MAX_VALUES];
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [data-file]\n", argv[0]);
        return EXIT_FAILURE;
    }
    int n = readData(argc == 2 ? argv[1] : "lab11.dat", data);
    if (n < 0) return EXIT_FAILURE;
    bst tree = createBST();
    for (int i = 0; i < n; ++i) insertItem(tree, data[i]);
    printf("BST built from %d data values:\n", n);
    showTree(tree);
    sort(data, n);
    printf("\nSorted array: ");
    for (int i = 0; i < n; ++i) printf("%d ", data[i]);
    printf("\n\nBinary search and BST search:\n");
    /* Verify every stored key plus a guaranteed absent key. */
    for (int i = 0; i < n; ++i) {
        assert(binSearch(data, n, data[i]) > 0);
        assert(contains(tree, data[i]));
    }
    assert(binSearch(data, n, 0) == -1);
    assert(!contains(tree, 0));
    assert(binSearch(data, 0, 1) == -1);
    srand((unsigned int)time(NULL));
    
    for (int i = 0; i < 10; ++i) {
        int key = 1 + rand() % 100;
        int compares = binSearch(data, n, key);
        bool found = contains(tree, key);
        assert((compares != -1) == found);
        printf("Key %3d: binary search ", key);
        if (compares == -1) printf("not found");
        else printf("found (%d key comparisons)", compares);
        printf("; BST %s\n", found ? "found" : "not found");
    }
    freeBST(tree);
    printf("\nBST operation checks:\n");
    testRemoval();
    puts("All checks passed.");
    return EXIT_SUCCESS;
}
