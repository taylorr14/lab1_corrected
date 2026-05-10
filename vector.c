#include "vector.h"
#include <stdio.h>
#include <stdlib.h>

int vec_init(Vector *vector, const FieldInfo *field_info, size_t length)
{
    if (vector == NULL || field_info == NULL || length == 0) {
        return 0;
    }

    vector->field_info = field_info;

    if (!da_init(&vector->array, field_info, length)) {
        vector->field_info = NULL;
        return 0;
    }

    return 1;
}

void vec_free(Vector *vector)
{
    if (vector == NULL) {
        return;
    }

    da_free(&vector->array);
    vector->field_info = NULL;
}

Vector *vec_create(const FieldInfo *field_info, size_t length)
{
    Vector *vector = malloc(sizeof(Vector));

    if (vector == NULL) {
        return NULL;
    }

    if (!vec_init(vector, field_info, length)) {
        free(vector);
        return NULL;
    }

    return vector;
}

void vec_destroy(Vector *vector)
{
    if (vector == NULL) {
        return;
    }

    vec_free(vector);
    free(vector);
}

size_t vec_length(const Vector *vector)
{
    if (vector == NULL) {
        return 0;
    }

    return da_get_size(&vector->array);
}

void *vec_get(const Vector *vector, size_t index)
{
    if (vector == NULL) {
        return NULL;
    }

    return da_get(&vector->array, index);
}

int vec_set(Vector *vector, size_t index, const void *element)
{
    if (vector == NULL) {
        return 0;
    }

    return da_set(&vector->array, index, element);
}

void vec_print(const Vector *vector)
{
    if (vector == NULL) {
        printf("NULL");
        return;
    }

    da_print(&vector->array);
}

int vec_input(Vector *vector)
{
    void *buffer;

    if (vector == NULL || vector->field_info == NULL) {
        return 0;
    }

    if (vector->field_info->input == NULL) {
        return 0;
    }

    buffer = malloc(vector->field_info->element_size);
    if (buffer == NULL) {
        return 0;
    }

    printf("Введите %zu элементов:\n", vec_length(vector));
    for (size_t i = 0; i < vec_length(vector); i++) {
        printf("  Элемент %zu: ", i + 1);
        if (!vector->field_info->input(buffer)) {
            free(buffer);
            return 0;
        }
        vec_set(vector, i, buffer);
    }

    free(buffer);
    return 1;
}

static int same_vector_type(const Vector *a, const Vector *b)
{
    return a != NULL && b != NULL && a->field_info == b->field_info;
}

static int same_vector_size(const Vector *a, const Vector *b)
{
    return vec_length(a) == vec_length(b);
}

static int can_add_to_result(
    const Vector *result,
    const Vector *a,
    const Vector *b
)
{
    return same_vector_type(result, a)
        && same_vector_type(a, b)
        && same_vector_size(result, a)
        && same_vector_size(a, b);
}

int vec_add(Vector *result, const Vector *a, const Vector *b)
{
    if (!can_add_to_result(result, a, b)) {
        fprintf(stderr, "Ошибка: векторы несовместимы\n");
        return 0;
    }

    for (size_t i = 0; i < vec_length(a); i++) {
        result->field_info->add(
            vec_get(result, i),
            vec_get(a, i),
            vec_get(b, i)
        );
    }

    return 1;
}

int vec_dot_product(void *result, const Vector *a, const Vector *b)
{
    void *product;

    if (result == NULL || !same_vector_type(a, b) || !same_vector_size(a, b)) {
        fprintf(stderr, "Ошибка: векторы несовместимы\n");
        return 0;
    }

    product = malloc(a->field_info->element_size);
    if (product == NULL) {
        return 0;
    }

    a->field_info->zero(result);

    for (size_t i = 0; i < vec_length(a); i++) {
        a->field_info->multiply(product, vec_get(a, i), vec_get(b, i));
        a->field_info->add(result, result, product);
    }

    free(product);
    return 1;
}
