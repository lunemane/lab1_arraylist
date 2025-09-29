#include "arraylist.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ArrayList *arraylist_create(size_t initial_capacity) {
    if (initial_capacity == 0) initial_capacity = 1; // мінімальна ємність
    ArrayList *list = malloc(sizeof(ArrayList));
    if (!list) {
        fprintf(stderr, "arraylist_create: failed to allocate memory for list\n");
        return NULL;
    }

    list->data = malloc(initial_capacity * sizeof(void *));
    if (!list->data) {
        fprintf(stderr, "arraylist_create: failed to allocate memory for data\n");
        free(list);
        return NULL;
    }

    list->size = 0;
    list->capacity = initial_capacity;
    return list;
}

void arraylist_destroy(ArrayList *list, void (*free_item)(void *)) {
    if (!list) {
        fprintf(stderr, "arraylist_destroy: list is NULL\n");
        return;
    }
    if (free_item) {
        for (size_t i = 0; i < list->size; i++) {
            if (list->data[i]) {
                free_item(list->data[i]);
            }
        }
    }
    free(list->data);
    free(list);
}

static int arraylist_resize(ArrayList *list, size_t new_capacity) {
    if (!list) {
        fprintf(stderr, "arraylist_resize: list is NULL\n");
        return -1;
    }
    if (new_capacity == 0) new_capacity = 1; // мінімальна ємність
    void **new_data = realloc(list->data, new_capacity * sizeof(void *));
    if (!new_data) {
        fprintf(stderr, "arraylist_resize: failed to reallocate memory\n");
        return -1;
    }
    list->data = new_data;
    list->capacity = new_capacity;
    return 0;
}

int arraylist_add(ArrayList *list, void *item) {
    if (!list) {
        fprintf(stderr, "arraylist_add: list is NULL\n");
        return -1;
    }
    if (list->size >= list->capacity) {
        size_t new_capacity = list->capacity ? list->capacity * 2 : 1;
        if (arraylist_resize(list, new_capacity) != 0) {
            fprintf(stderr, "arraylist_add: resize failed\n");
            return -1;
        }
    }
    list->data[list->size++] = item;
    return 0;
}

int arraylist_insert(ArrayList *list, size_t index, void *item) {
    if (!list) {
        fprintf(stderr, "arraylist_insert: list is NULL\n");
        return -1;
    }
    if (index > list->size) {
        fprintf(stderr, "arraylist_insert: index %zu out of bounds (size=%zu)\n", index, list->size);
        return -1;
    }
    if (list->size >= list->capacity) {
        size_t new_capacity = list->capacity ? list->capacity * 2 : 1;
        if (arraylist_resize(list, new_capacity) != 0) {
            fprintf(stderr, "arraylist_insert: resize failed\n");
            return -1;
        }
    }
    memmove(&list->data[index + 1], &list->data[index],
            (list->size - index) * sizeof(void *));
    list->data[index] = item;
    list->size++;
    return 0;
}

void *arraylist_get(ArrayList *list, size_t index) {
    if (!list) {
        fprintf(stderr, "arraylist_get: list is NULL\n");
        return NULL;
    }
    if (index >= list->size) {
        fprintf(stderr, "arraylist_get: index %zu out of bounds (size=%zu)\n", index, list->size);
        return NULL;
    }
    return list->data[index];
}

int arraylist_set(ArrayList *list, size_t index, void *item) {
    if (!list) {
        fprintf(stderr, "arraylist_set: list is NULL\n");
        return -1;
    }
    if (index >= list->size) {
        fprintf(stderr, "arraylist_set: index %zu out of bounds (size=%zu)\n", index, list->size);
        return -1;
    }
    list->data[index] = item;
    return 0;
}

int arraylist_remove(ArrayList *list, size_t index) {
    if (!list) {
        fprintf(stderr, "arraylist_remove: list is NULL\n");
        return -1;
    }
    if (index >= list->size) {
        fprintf(stderr, "arraylist_remove: index %zu out of bounds (size=%zu)\n", index, list->size);
        return -1;
    }
    memmove(&list->data[index], &list->data[index + 1],
            (list->size - index - 1) * sizeof(void *));
    list->size--;
    return 0;
}
size_t arraylist_size(ArrayList *list) {
    if (!list) {
        fprintf(stderr, "arraylist_size: list is NULL\n");
        return 0;
    }
    return list->size;
}
