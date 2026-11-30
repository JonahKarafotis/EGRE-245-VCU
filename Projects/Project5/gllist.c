// Project 5: Generic Linked List
// Name: Jonah Karafotis
// adds the work from previous labs 7 and 8
// uses void * instead of int so we can store different types of data
// keeps track of the first node, last node, and list size
#include "gllist.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

struct glnode {
    void *data;
    struct glnode *next;
};
struct gllistType {
    struct glnode *head, *tail;
    int size;
};

gllist glCreate(void)
{
    gllist list = malloc(sizeof *list);
    if (list == NULL) {
        fprintf(stderr, "Unable to allocate list memory\n");
        exit(EXIT_FAILURE);
    }
    list->head = list->tail = NULL;
    list->size = 0;
    return list;
}

void glFree(gllist list)
{
    if (list == NULL) return;
    while (list->head != NULL) glPopFront(list);
    free(list);
}

int glSize(gllist list)
{
    int size = list->size;
    return size;
}
bool glFull(gllist list)
{
    if (list->size == INT_MAX) return true;
    struct glnode *probe = malloc(sizeof *probe);
    bool full = probe == NULL;
    free(probe);
    return full;
}

void glAdd(gllist list, void *item, int pos)
{
    // checks for a negative position like the previous lab
    if (pos < 0) {
        fputs("Warning: position must be nonnegative; list unchanged.\n", stderr);
        return;
    }
    if (list->size == INT_MAX) {
        fputs("Linked list size limit reached\n", stderr);
        exit(EXIT_FAILURE);
    }
    struct glnode *newNode = malloc(sizeof *newNode);
    if (newNode == NULL) {
        fprintf(stderr, "Unable to allocate a list node\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = item;

    // adds the work from previous lab
    // empty lists make the new node the head
    // position 0 also makes the new node the head
    if (list->head == NULL || pos == 0) {
        newNode->next = list->head;
        list->head = newNode;
        if (newNode->next == NULL) list->tail = newNode;
    } else {
        // moves to the node before our position or stops at the end
        struct glnode *current = list->head;
        for (int i = 1; i < pos && current->next != NULL; i++) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
        if (newNode->next == NULL) list->tail = newNode;
    }
    list->size++;
}

void *glPopFront(gllist list) {
    if (list->head == NULL) return NULL;
    // removes the first node like we did in lab 7
    // saves the data before freeing the node
    struct glnode *node = list->head;
    void *data = node->data;
    list->head = node->next;
    if (list->head == NULL) list->tail = NULL;
    free(node);
    list->size--;
    return data;
}
void *glFront(gllist list)
{
    void *data = list->head->data;
    return data;
}

void *glRear(gllist list)
{
    void *data = list->tail->data;
    return data;
}

gliter glBegin(gllist list)
{
    gliter first = list->head;
    return first;
}

gliter glNext(gliter it)
{
    gliter next = it->next;
    return next;
}

void *glData(gliter it)
{
    void *data = it->data;
    return data;
}
