#include <stdio.h>
#include <stdlib.h>
#include "arraylist.h"

int main(void) {
    ArrayList *al = arraylist_create(4);
    if (!al) {
        fprintf(stderr, "alloc fail\n");
        return 1;
    }

    printf("ArrayList created. size=%zu\n", arraylist_size(al));

    int a = 10, b = 20, c = 30;
    arraylist_add(al, &a);
    arraylist_add(al, &b);
    arraylist_add(al, &c);

    printf("Added 3 items. size=%zu\n", arraylist_size(al));
    printf("Item[1] = %d\n", *(int *)arraylist_get(al, 1));

    int d = 99;
    arraylist_insert(al, 1, &d);
    printf("Inserted 99 at index 1. Item[1] = %d\n", *(int *)arraylist_get(al, 1));

    arraylist_remove(al, 2);
    printf("Removed index 2. size=%zu\n", arraylist_size(al));

    arraylist_destroy(al, NULL);
    return 0;
}
