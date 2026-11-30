#ifndef ITEMTYPE_H
#define ITEMTYPE_H
#include <limits.h>
#define NULLITEM INT_MIN
typedef int itemType;
void freeItemType(itemType item);
int itemcmp(itemType a, itemType b);
char *toItemString(itemType item);
#endif
