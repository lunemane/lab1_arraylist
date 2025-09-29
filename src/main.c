#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arraylist.h"

int main(void) {
    ArrayList *al = arraylist_create(4);
    if (!al) {
        fprintf(stderr, "alloc fail\n");
        return 1;
    }

    printf("ArrayList created. size=%zu\n", arraylist_size(al));

    // Додавання цілих чисел
    int *a = malloc(sizeof(int)); *a = 10;
    int *b = malloc(sizeof(int)); *b = 20;
    int *c = malloc(sizeof(int)); *c = 30;
    if (arraylist_add(al, a) != 0) {
        fprintf(stderr, "failed to add a\n");
        arraylist_destroy(al, free);
        return 1;
    }
    if (arraylist_add(al, b) != 0) {
        fprintf(stderr, "failed to add b\n");
        arraylist_destroy(al, free);
        return 1;
    }
    if (arraylist_add(al, c) != 0) {
        fprintf(stderr, "failed to add c\n");
        arraylist_destroy(al, free);
        return 1;
    }

    printf("Added 3 integers. size=%zu\n", arraylist_size(al));
    void *item = arraylist_get(al, 1);
    if (item) {
        printf("Item[1] = %d\n", *(int *)item);
    } else {
        fprintf(stderr, "failed to get item at index 1\n");
        arraylist_destroy(al, free);
        return 1;
    }

    // Додавання рядка
    char *str = malloc(100); strcpy(str, "Hello, ArrayList!");
    if (arraylist_insert(al, 1, str) != 0) {
        fprintf(stderr, "failed to insert string\n");
        free(str);
        arraylist_destroy(al, free);
        return 1;
    }
    item = arraylist_get(al, 1);
    if (item) {
        printf("Inserted string at index 1. Item[1] = %s\n", (char *)item);
    } else {
        fprintf(stderr, "failed to get item at index 1\n");
        arraylist_destroy(al, free);
        return 1;
    }

    // Виведення всіх елементів
    printf("All elements:\n");
    for (size_t i = 0; i < arraylist_size(al); i++) {
        void *item = arraylist_get(al, i);
        if (item) {
            if (i == 1) {
                printf("Item[%zu] = %s (string)\n", i, (char *)item);
            } else {
                printf("Item[%zu] = %d (int)\n", i, *(int *)item);
            }
        }
    }

    if (arraylist_remove(al, 2) != 0) {
        fprintf(stderr, "failed to remove item at index 2\n");
        arraylist_destroy(al, free);
        return 1;
    }
    printf("Removed index 2. size=%zu\n", arraylist_size(al));

    arraylist_destroy(al, free);
    return 0;
}
