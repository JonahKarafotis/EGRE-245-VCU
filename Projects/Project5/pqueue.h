#ifndef PQUEUE_H
#define PQUEUE_H
#include <stdbool.h>

typedef struct pqueueType *pq;

// only freepq can take a NULL queue
pq createpq(void); // creates a new priority queue
void freepq(pq); // frees the queue, NULL is okay
        // the user handles freeing the item data
pq copy(pq q); // copies the queue using pointers to the same data

// priorities go from 0 to 100, 100 is the highest
void enq(pq q,void *item,int p); // adds an item with priority p
                                // same priorities go after the items already added
void deq(pq); // removes the first item from the queue
void *front(pq); // returns the first item without removing it
                // queue needs at least one item

int frontP(pq); // returns the priority of the first item
                // queue needs at least one item

void *rear(pq); // returns the last item without removing it
                // queue needs at least one item

int rearP(pq); // returns the priority of the last item
                // queue needs at least one item

int countP(pq q,int p); // counts the items with priority p
int pqSize(pq); // returns the number of items in the queue
bool pqEmpty(pq);
bool pqFull(pq);
char *pqToString(pq,char *f(const void*)); // converts the queue to a string
                                          // includes the data and priority with highest first
                                          // the user handles freeing the returned string
#endif
