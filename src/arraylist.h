#ifndef ARRAYLIST_H
#define ARRAYLIST_H

#include <stddef.h>

typedef struct {
    void **data;     // масив вказівників на елементи
    size_t size;     // кількість елементів
    size_t capacity; // виділена ємність
} ArrayList;

ArrayList *arraylist_create(size_t initial_capacity);
void arraylist_destroy(ArrayList *list, void (*free_item)(void *));
int arraylist_add(ArrayList *list, void *item);
int arraylist_insert(ArrayList *list, size_t index, void *item);
void *arraylist_get(ArrayList *list, size_t index);
int arraylist_set(ArrayList *list, size_t index, void *item);
int arraylist_remove(ArrayList *list, size_t index);
size_t arraylist_size(ArrayList *list);

#endif
