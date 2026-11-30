// Project 5: Test Driver
// Name: Jonah Karafotis
#include "pqueue.h"
#include "gllist.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *asString(const void *item)
{
    char *text = (char *)item;
    return text;
}

int main(void)
{
    // tests the lab 8 cases with pointers instead of integers

    printf("Linked list tests\n");
    int two = 2, three = 3, four = 4, six = 6, eight = 8;
    gllist list = glCreate();
    printf("Adding 4 to an empty list\n");
    glAdd(list, &four, 0);   // add to an empty list
    printf("Adding 2 at the front\n");
    glAdd(list, &two, 0);    // add at the front
    printf("Adding 3 in the middle\n");
    glAdd(list, &three, 1);  // add in the middle
    printf("Adding 6 at the end\n");
    glAdd(list, &six, 3);    // add at the end
    printf("Trying position -1 (a warning is expected)\n");
    fflush(stdout);
    glAdd(list, &eight, -1); // negative positions leave the list unchanged
    assert(glSize(list) == 4);
    printf("Adding 8 past the list size, so it goes at the end\n");
    glAdd(list, &eight, 100); // positions past the size add at the end
    int *expected[] = {&two, &three, &four, &six, &eight};
    assert(glRear(list) == &eight);
    for (int i = 0; i < 5; i++) {
        printf("Removing %d from the front\n", *expected[i]);
        assert(glFront(list) == expected[i]);
        assert(glPopFront(list) == expected[i]);
    }
    assert(glSize(list) == 0 && glPopFront(list) == NULL);
    printf("Adding 4 again after emptying the list\n");
    glAdd(list, &four, 100); // adds to the list again after removing everything
    assert(glFront(list) == &four && glRear(list) == &four);
    glFree(list);

    // tests the required queue functions

    printf("\nPriority queue tests\nCreating an empty queue\n");
    pq q = createpq();
    assert(pqEmpty(q) && pqSize(q) == 0 && !pqFull(q));
    char *text = pqToString(q, asString);
    assert(strcmp(text, "[]") == 0);
    free(text);
    printf("Copying and freeing an empty queue\n");
    pq emptyCopy = copy(q);
    freepq(emptyCopy);
    printf("Trying to remove from an empty queue\n");
    deq(q);
    char low[] = "low", first[] = "first", second[] = "second";
    char high[] = "high", last[] = "last";
    printf("Adding low with priority 0\n");
    enq(q, low, 0);
    printf("Adding first with priority 50\n");
    enq(q, first, 50);
    printf("Adding high with priority 100\n");
    enq(q, high, 100);
    printf("Adding second with priority 50\n");
    enq(q, second, 50);
    printf("Adding last with priority 0\n");
    enq(q, last, 0);
    printf("Checking front, rear, priorities, and counts\n");
    assert(front(q) == high && frontP(q) == 100);
    assert(rear(q) == last && rearP(q) == 0);
    assert(countP(q, 0) == 2 && countP(q, 50) == 2);
    assert(countP(q, 100) == 1 && countP(q, 25) == 0);
    text = pqToString(q, asString);
    assert(strcmp(text, "[(high, 100), (first, 50), (second, 50), (low, 0), (last, 0)]") == 0);
    printf("Queue: %s\n", text);
    free(text);

    printf("\nCopying the queue\n");
    pq duplicate = copy(q);
    printf("Removing high from the original; the copy should still start with high\n");
    deq(q);
    assert(front(duplicate) == high && front(q) == first);
    printf("Changing first to First to check that both queues share the data\n");
    first[0] = 'F'; // both queues use the same data so both should see the change
    printf("Removing high from the copy\n");
    deq(duplicate);
    assert(front(duplicate) == first && *(char *)front(duplicate) == 'F');
    printf("Freeing the original queue; the copy should still work\n");
    freepq(q);
    assert(front(duplicate) == first);
    printf("Removing First from the copy\n");
    deq(duplicate);
    assert(front(duplicate) == second);
    printf("Removing second from the copy\n");
    deq(duplicate);
    assert(front(duplicate) == low);
    printf("Removing low from the copy\n");
    deq(duplicate);
    assert(front(duplicate) == last && rear(duplicate) == last);
    printf("Removing last; the copy should now be empty\n");
    deq(duplicate);
    assert(pqEmpty(duplicate));
    printf("Adding a NULL item with priority 100\n");
    enq(duplicate, NULL, 100);
    assert(front(duplicate) == NULL && pqSize(duplicate) == 1);
    freepq(duplicate);
    printf("Checking that freeing a NULL queue is okay\n");
    freepq(NULL);

    // tests a long string to check that we make enough space
    printf("\nConverting a queue with a 4096-character item to a string\n");
    char longItem[4097];
    memset(longItem, 'x', sizeof longItem - 1);
    longItem[sizeof longItem - 1] = '\0';
    q = createpq();
    enq(q, longItem, 100);
    text = pqToString(q, asString);
    assert(strlen(text) == 4105);
    assert(strncmp(text, "[(", 2) == 0);
    assert(strcmp(text + 4098, ", 100)]") == 0);
    free(text);
    freepq(q);

    puts("\nAll priority queue tests passed.");
    return EXIT_SUCCESS;
}
