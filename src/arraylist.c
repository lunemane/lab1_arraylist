#include "arraylist.h"
#include <stdlib.h>
#include <string.h>

ArrayList *arraylist_create(size_t initial_capacity) {
    ArrayList *list = malloc(sizeof(ArrayList));
    if (!list) return NULL;

    list->data = malloc(initial_capacity * sizeof(void *));
    if (!list->data) {
        free(list);
        return NULL;
    }

    list->size = 0;
    list->capacity = initial_capacity;
    return list;
}

void arraylist_destroy(ArrayList *list, void (*free_item)(void *)) {
    if (!list) return;
    if (free_item) {
        for (size_t i = 0; i < list->size; i++) {
            free_item(list->data[i]);
        }
    }
    free(list->data);
    free(list);
}

static int arraylist_resize(ArrayList *list, size_t new_capacity) {
    void **new_data = realloc(list->data, new_capacity * sizeof(void *));
    if (!new_data) return -1;
    list->data = new_data;
    list->capacity = new_capacity;
    return 0;
}

int arraylist_add(ArrayList *list, void *item) {
    if (list->size >= list->capacity) {
        if (arraylist_resize(list, list->capacity * 2) != 0) return -1;
    }
    list->data[list->size++] = item;
    return 0;
}

int arraylist_insert(ArrayList *list, size_t index, void *item) {
    if (index > list->size) return -1;
    if (list->size >= list->capacity) {
        if (arraylist_resize(list, list->capacity * 2) != 0) return -1;
    }
    memmove(&list->data[index + 1], &list->data[index],
            (list->size - index) * sizeof(void *));
    list->data[index] = item;
    list->size++;
    return 0;
}

void *arraylist_get(ArrayList *list, size_t index) {
    if (index >= list->size) return NULL;
    return list->data[index];
}

int arraylist_set(ArrayList *list, size_t index, void *item) {
    if (index >= list->size) return -1;
    list->data[index] = item;
    return 0;
}

int arraylist_remove(ArrayList *list, size_t index) {
    if (index >= list->size) return -1;
    memmove(&list->data[index], &list->data[index + 1],
            (list->size - index - 1) * sizeof(void *));
    list->size--;
    return 0;
}

size_t arraylist_size(ArrayList *list) {
    return list->size;
}
