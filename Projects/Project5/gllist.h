#ifndef GLLIST_H
#define GLLIST_H
#include <stdbool.h>
typedef struct gllistType *gllist;
typedef const struct glnode *gliter;
gllist glCreate(void);
void glFree(gllist list);
int glSize(gllist list);
bool glFull(gllist list);
void glAdd(gllist list, void *item, int pos);
void *glPopFront(gllist list);
void *glFront(gllist list);
void *glRear(gllist list);
gliter glBegin(gllist list);
gliter glNext(gliter it);
void *glData(gliter it);
#endif
