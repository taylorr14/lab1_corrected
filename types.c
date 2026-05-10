#include "types.h"
#include <stdio.h>

static void int_copy(void *dest, const void *src)
{
    *(int *)dest = *(const int *)src;
}

static void int_add(void *result, const void *a, const void *b)
{
    *(int *)result = *(const int *)a + *(const int *)b;
}

static void int_multiply(void *result, const void *a, const void *b)
{
    *(int *)result = *(const int *)a * *(const int *)b;
}

static void int_zero(void *result)
{
    *(int *)result = 0;
}

static void int_print(const void *data)
{
    printf("%d", *(const int *)data);
}

static int int_input(void *result)
{
    return scanf("%d", (int *)result) == 1;
}

static void double_copy(void *dest, const void *src)
{
    *(double *)dest = *(const double *)src;
}

static void double_add(void *result, const void *a, const void *b)
{
    *(double *)result = *(const double *)a + *(const double *)b;
}

static void double_multiply(void *result, const void *a, const void *b)
{
    *(double *)result = *(const double *)a * *(const double *)b;
}

static void double_zero(void *result)
{
    *(double *)result = 0.0;
}

static void double_print(const void *data)
{
    printf("%.2f", *(const double *)data);
}

static int double_input(void *result)
{
    return scanf("%lf", (double *)result) == 1;
}

static void complex_copy(void *dest, const void *src)
{
    *(Complex *)dest = *(const Complex *)src;
}

static void complex_add(void *result, const void *a, const void *b)
{
    const Complex *left = (const Complex *)a;
    const Complex *right = (const Complex *)b;
    Complex *res = (Complex *)result;

    res->real = left->real + right->real;
    res->imag = left->imag + right->imag;
}

static void complex_multiply(void *result, const void *a, const void *b)
{
    const Complex *left = (const Complex *)a;
    const Complex *right = (const Complex *)b;
    Complex *res = (Complex *)result;

    double real = left->real * right->real - left->imag * right->imag;
    double imag = left->real * right->imag + left->imag * right->real;

    res->real = real;
    res->imag = imag;
}

static void complex_zero(void *result)
{
    Complex *res = (Complex *)result;
    res->real = 0.0;
    res->imag = 0.0;
}

static void complex_print(const void *data)
{
    const Complex *value = (const Complex *)data;

    if (value->imag < 0.0) {
        printf("%.2f - %.2fi", value->real, -value->imag);
    } else {
        printf("%.2f + %.2fi", value->real, value->imag);
    }
}

static int complex_input(void *result)
{
    Complex *value = (Complex *)result;
    return scanf("%lf %lf", &value->real, &value->imag) == 2;
}

static const FieldInfo INT_FIELD_INFO = {
    .element_size = sizeof(int),
    .copy = int_copy,
    .add = int_add,
    .multiply = int_multiply,
    .zero = int_zero,
    .print = int_print,
    .input = int_input
};

static const FieldInfo DOUBLE_FIELD_INFO = {
    .element_size = sizeof(double),
    .copy = double_copy,
    .add = double_add,
    .multiply = double_multiply,
    .zero = double_zero,
    .print = double_print,
    .input = double_input
};

static const FieldInfo COMPLEX_FIELD_INFO = {
    .element_size = sizeof(Complex),
    .copy = complex_copy,
    .add = complex_add,
    .multiply = complex_multiply,
    .zero = complex_zero,
    .print = complex_print,
    .input = complex_input
};

const FieldInfo *get_int_field_info(void)
{
    return &INT_FIELD_INFO;
}

const FieldInfo *get_double_field_info(void)
{
    return &DOUBLE_FIELD_INFO;
}

const FieldInfo *get_complex_field_info(void)
{
    return &COMPLEX_FIELD_INFO;
}
