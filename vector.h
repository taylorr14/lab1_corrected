#ifndef VECTOR_H
#define VECTOR_H

#include "dynamic_array.h"
#include "field_info.h"
#include <stddef.h>

typedef struct Vector {
    const FieldInfo *field_info;
    DynamicArray array;
} Vector;

int vec_init(Vector *vector, const FieldInfo *field_info, size_t length);
void vec_free(Vector *vector);

Vector *vec_create(const FieldInfo *field_info, size_t length);
void vec_destroy(Vector *vector);

size_t vec_length(const Vector *vector);
void *vec_get(const Vector *vector, size_t index);
int vec_set(Vector *vector, size_t index, const void *element);
void vec_print(const Vector *vector);
int vec_input(Vector *vector);

int vec_add(Vector *result, const Vector *a, const Vector *b);// теперь операции над векторами тоже принимают результат отдельным элементом 
int vec_dot_product(void *result, const Vector *a, const Vector *b);

#endif
