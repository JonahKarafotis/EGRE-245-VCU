// Project 5: Generic Priority Queue
// Name: Jonah Karafotis
// uses our linked list to store the items and priorities
// higher priorities go first
// same priorities stay in the order we added them
#include "pqueue.h"
#include "gllist.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct entry {
    void *item;
    int priority;
};
struct pqueueType {
    gllist items;
};

pq createpq(void)
{
    pq q = malloc(sizeof *q);
    if (q == NULL) {
        fprintf(stderr, "Unable to allocate queue memory\n");
        exit(EXIT_FAILURE);
    }
    q->items = glCreate();
    return q;
}

void freepq(pq q)
{
    if (q == NULL) return;
    while (!pqEmpty(q)) deq(q);
    glFree(q->items);
    free(q);
}

void enq(pq q, void *item, int p)
{
    if (p < 0 || p > 100) {
        fprintf(stderr, "Priority must be between 0 and 100\n");
        exit(EXIT_FAILURE);
    }
    struct entry *e = malloc(sizeof *e);
    if (e == NULL) {
        fprintf(stderr, "Unable to allocate item memory\n");
        exit(EXIT_FAILURE);
    }
    e->item = item;
    e->priority = p;
    // finds where to add the new item
    // skips the same priorities so our new item goes after them
    // adds the item using the work from lab 8
    int pos = 0;
    for (gliter it = glBegin(q->items); it != NULL; it = glNext(it)) {
        const struct entry *current = glData(it);
        if (current->priority < p) break;
        pos++;
    }
    glAdd(q->items, e, pos);
}

void deq(pq q)
{
    // frees our item and priority structure but keeps the actual data
    // empty queues have nothing to remove
    free(glPopFront(q->items));
}

void *front(pq q)
{
    struct entry *first = glFront(q->items);
    void *item = first->item;
    return item;
}

int frontP(pq q)
{
    struct entry *first = glFront(q->items);
    int priority = first->priority;
    return priority;
}

void *rear(pq q)
{
    struct entry *last = glRear(q->items);
    void *item = last->item;
    return item;
}

int rearP(pq q)
{
    struct entry *last = glRear(q->items);
    int priority = last->priority;
    return priority;
}

int pqSize(pq q)
{
    int size = glSize(q->items);
    return size;
}

bool pqEmpty(pq q)
{
    int size = pqSize(q);
    bool empty = size == 0;
    return empty;
}
bool pqFull(pq q)
{
    if (glFull(q->items)) return true;
    struct entry *probe = malloc(sizeof *probe);
    bool full = probe == NULL;
    free(probe);
    return full;
}
int countP(pq q, int p)
{
    if (p < 0 || p > 100) {
        fprintf(stderr, "Priority must be between 0 and 100\n");
        exit(EXIT_FAILURE);
    }
    int count = 0;
    for (gliter it = glBegin(q->items); it != NULL; it = glNext(it)) {
        const struct entry *e = glData(it);
        if (e->priority == p) count++;
    }
    return count;
}
pq copy(pq q)
{
    pq result = createpq();
    for (gliter it = glBegin(q->items); it != NULL; it = glNext(it)) {
        const struct entry *e = glData(it);
        enq(result, e->item, e->priority);
    }
    return result;
}

char *pqToString(pq q, char *f(const void *))
{
    // starts with an empty queue string
    char *text = malloc(3);
    if (text == NULL) {
        fprintf(stderr, "Unable to allocate string memory\n");
        exit(EXIT_FAILURE);
    }
    strcpy(text, "[]");
    size_t used = 1;

    for (gliter it = glBegin(q->items); it != NULL; it = glNext(it)) {
        const struct entry *e = glData(it);
        // gets the item text, the caller handles freeing it if needed
        char *item = f(e->item);
        if (item == NULL) {
            free(text);
            fprintf(stderr, "Item text cannot be NULL\n");
            exit(EXIT_FAILURE);
        }

        // makes enough room for the item, priority, commas, and brackets
        size_t length = strlen(item);
        if (used > SIZE_MAX - 16 || length > SIZE_MAX - used - 16) {
            free(text);
            fprintf(stderr, "Queue string is too long\n");
            exit(EXIT_FAILURE);
        }
        size_t needed = used + length + 16;
        char *newText = realloc(text, needed);
        if (newText == NULL) {
            free(text);
            fprintf(stderr, "Unable to allocate string memory\n");
            exit(EXIT_FAILURE);
        }
        text = newText;

        // writes over the closing bracket and adds it back after the new item
        if (used > 1) {
            text[used++] = ',';
            text[used++] = ' ';
        }
        used += (size_t)snprintf(text + used, needed - used, "(%s, %d)", item, e->priority);
        text[used] = ']';
        text[used + 1] = '\0';
    }
    return text;
}
