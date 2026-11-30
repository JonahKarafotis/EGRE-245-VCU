#include <stdio.h>
#include "itemType.h"

/* Integers do not own any dynamically allocated storage. */
void freeItemType(itemType item) { (void)item; }
int itemcmp(itemType a, itemType b) { return (a > b) - (a < b); }
char *toItemString(itemType item) {
    static char text[sizeof(int) * CHAR_BIT + 2];
    snprintf(text, sizeof text, "%d", item);
    return text;
}
