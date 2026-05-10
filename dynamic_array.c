#include "dynamic_array.h"
#include <stdio.h>
#include <stdlib.h>

#define INIT_CAPACITY 4
#define GROWTH_FACTOR 2

static size_t start_capacity(size_t size)
{
    return size > INIT_CAPACITY ? size : INIT_CAPACITY;
}

int da_init(DynamicArray *array, const FieldInfo *type_info, size_t size)
{
    if (array == NULL || type_info == NULL || type_info->element_size == 0) {
        return 0;
    }

    array->size = size;
    array->capacity = start_capacity(size);
    array->type_info = type_info;
    array->data = malloc(array->capacity * type_info->element_size);

    if (array->data == NULL) {
        array->size = 0;
        array->capacity = 0;
        array->type_info = NULL;
        return 0;
    }

    for (size_t i = 0; i < size; i++) {
        void *element = (char *)array->data + i * type_info->element_size;
        type_info->zero(element);
    }

    return 1;
}

void da_free(DynamicArray *array)
{
    if (array == NULL) {
        return;
    }

    free(array->data);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
    array->type_info = NULL;
}

DynamicArray *da_create(const FieldInfo *type_info)
{
    DynamicArray *array = malloc(sizeof(DynamicArray));

    if (array == NULL) {
        return NULL;
    }

    if (!da_init(array, type_info, 0)) {
        free(array);
        return NULL;
    }

    return array;
}

void da_destroy(DynamicArray *array)
{
    if (array == NULL) {
        return;
    }

    da_free(array);
    free(array);
}

static int da_resize(DynamicArray *array)
{
    size_t new_capacity = array->capacity * GROWTH_FACTOR;
    void *new_data = realloc(
        array->data,
        new_capacity * array->type_info->element_size
    );

    if (new_data == NULL) {
        return 0;
    }

    array->data = new_data;
    array->capacity = new_capacity;
    return 1;
}

int da_push_back(DynamicArray *array, const void *element)
{
    void *dest;

    if (array == NULL || element == NULL) {
        return 0;
    }

    if (array->size == array->capacity && !da_resize(array)) {
        return 0;
    }

    dest = (char *)array->data + array->size * array->type_info->element_size;
    array->type_info->copy(dest, element);
    array->size++;
    return 1;
}

void *da_get(const DynamicArray *array, size_t index)
{
    if (array == NULL || index >= array->size) {
        return NULL;
    }

    return (char *)array->data + index * array->type_info->element_size;
}

int da_set(DynamicArray *array, size_t index, const void *element)
{
    void *dest;

    if (array == NULL || element == NULL || index >= array->size) {
        return 0;
    }

    dest = da_get(array, index);
    array->type_info->copy(dest, element);
    return 1;
}

size_t da_get_size(const DynamicArray *array)
{
    if (array == NULL) {
        return 0;
    }

    return array->size;
}

void da_print(const DynamicArray *array)
{
    if (array == NULL) {
        printf("NULL");
        return;
    }

    printf("[");
    for (size_t i = 0; i < array->size; i++) {
        array->type_info->print(da_get(array, i));
        if (i + 1 < array->size) {
            printf(", ");
        }
    }
    printf("]");
}
