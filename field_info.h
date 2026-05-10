#ifndef FIELD_INFO_H
#define FIELD_INFO_H

#include <stddef.h>

typedef struct FieldInfo {
    size_t element_size;
    void (*copy)(void *dest, const void *src);
    void (*add)(void *result, const void *a, const void *b);
    void (*multiply)(void *result, const void *a, const void *b);
    void (*zero)(void *result);
    void (*print)(const void *data);
    int (*input)(void *result);
} FieldInfo;

#endif
