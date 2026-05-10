#ifndef TYPES_H
#define TYPES_H

#include "field_info.h"

typedef struct Complex {
    double real;
    double imag;
} Complex;

const FieldInfo *get_int_field_info(void);
const FieldInfo *get_double_field_info(void);
const FieldInfo *get_complex_field_info(void);

#endif
