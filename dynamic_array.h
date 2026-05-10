#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "field_info.h"
#include <stddef.h>

typedef struct DynamicArray {
    void *data;
    size_t size;
    size_t capacity;
    const FieldInfo *type_info;
} DynamicArray;

int da_init(DynamicArray *array, const FieldInfo *type_info, size_t size);
void da_free(DynamicArray *array);

DynamicArray *da_create(const FieldInfo *type_info);
void da_destroy(DynamicArray *array);
int da_push_back(DynamicArray *array, const void *element);

void *da_get(const DynamicArray *array, size_t index);
int da_set(DynamicArray *array, size_t index, const void *element);
size_t da_get_size(const DynamicArray *array);
void da_print(const DynamicArray *array);

#endif
