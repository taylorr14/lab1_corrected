#include "types.h"
#include "vector.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define EPS 1e-9

static void test_int_create(void)
{
    Vector *vector = vec_create(get_int_field_info(), 3);

    printf("  test_int_create: ");
    assert(vector != NULL);
    assert(vec_length(vector) == 3);
    assert(*(int *)vec_get(vector, 0) == 0);
    assert(*(int *)vec_get(vector, 1) == 0);
    assert(*(int *)vec_get(vector, 2) == 0);
    vec_destroy(vector);
    printf("OK\n");
}

static void test_int_set_get(void)
{
    Vector *vector = vec_create(get_int_field_info(), 3);
    int first = 10;
    int second = 20;
    int third = 30;

    printf("  test_int_set_get: ");
    vec_set(vector, 0, &first);
    vec_set(vector, 1, &second);
    vec_set(vector, 2, &third);
    assert(*(int *)vec_get(vector, 0) == 10);
    assert(*(int *)vec_get(vector, 1) == 20);
    assert(*(int *)vec_get(vector, 2) == 30);
    vec_destroy(vector);
    printf("OK\n");
}

static void test_int_add(void)
{
    Vector *a = vec_create(get_int_field_info(), 3);
    Vector *b = vec_create(get_int_field_info(), 3);
    Vector *sum = vec_create(get_int_field_info(), 3);
    int av[] = {1, 2, 3};
    int bv[] = {4, 5, 6};

    printf("  test_int_add: ");
    for (size_t i = 0; i < 3; i++) {
        vec_set(a, i, &av[i]);
        vec_set(b, i, &bv[i]);
    }

    assert(vec_add(sum, a, b));
    assert(*(int *)vec_get(sum, 0) == 5);
    assert(*(int *)vec_get(sum, 1) == 7);
    assert(*(int *)vec_get(sum, 2) == 9);

    vec_destroy(a);
    vec_destroy(b);
    vec_destroy(sum);
    printf("OK\n");
}

static void test_int_dot(void)
{
    Vector *a = vec_create(get_int_field_info(), 3);
    Vector *b = vec_create(get_int_field_info(), 3);
    int av[] = {1, 2, 3};
    int bv[] = {4, 5, 6};
    int dot = 0;

    printf("  test_int_dot: ");
    for (size_t i = 0; i < 3; i++) {
        vec_set(a, i, &av[i]);
        vec_set(b, i, &bv[i]);
    }

    assert(vec_dot_product(&dot, a, b));
    assert(dot == 32);

    vec_destroy(a);
    vec_destroy(b);
    printf("OK\n");
}

static void test_double_create(void)
{
    Vector *vector = vec_create(get_double_field_info(), 3);

    printf("  test_double_create: ");
    assert(vector != NULL);
    assert(vec_length(vector) == 3);
    assert(fabs(*(double *)vec_get(vector, 0)) < EPS);
    assert(fabs(*(double *)vec_get(vector, 1)) < EPS);
    assert(fabs(*(double *)vec_get(vector, 2)) < EPS);
    vec_destroy(vector);
    printf("OK\n");
}

static void test_double_set_get(void)
{
    Vector *vector = vec_create(get_double_field_info(), 3);
    double first = 1.1;
    double second = 2.2;
    double third = 3.3;

    printf("  test_double_set_get: ");
    vec_set(vector, 0, &first);
    vec_set(vector, 1, &second);
    vec_set(vector, 2, &third);
    assert(fabs(*(double *)vec_get(vector, 0) - 1.1) < EPS);
    assert(fabs(*(double *)vec_get(vector, 1) - 2.2) < EPS);
    assert(fabs(*(double *)vec_get(vector, 2) - 3.3) < EPS);
    vec_destroy(vector);
    printf("OK\n");
}

static void test_double_add(void)
{
    Vector *a = vec_create(get_double_field_info(), 3);
    Vector *b = vec_create(get_double_field_info(), 3);
    Vector *sum = vec_create(get_double_field_info(), 3);
    double av[] = {1.1, 2.2, 3.3};
    double bv[] = {0.9, 0.8, 0.7};

    printf("  test_double_add: ");
    for (size_t i = 0; i < 3; i++) {
        vec_set(a, i, &av[i]);
        vec_set(b, i, &bv[i]);
    }

    assert(vec_add(sum, a, b));
    assert(fabs(*(double *)vec_get(sum, 0) - 2.0) < EPS);
    assert(fabs(*(double *)vec_get(sum, 1) - 3.0) < EPS);
    assert(fabs(*(double *)vec_get(sum, 2) - 4.0) < EPS);

    vec_destroy(a);
    vec_destroy(b);
    vec_destroy(sum);
    printf("OK\n");
}

static void test_double_dot(void)
{
    Vector *a = vec_create(get_double_field_info(), 3);
    Vector *b = vec_create(get_double_field_info(), 3);
    double av[] = {1.0, 2.0, 3.0};
    double bv[] = {2.0, 3.0, 4.0};
    double dot = 0.0;

    printf("  test_double_dot: ");
    for (size_t i = 0; i < 3; i++) {
        vec_set(a, i, &av[i]);
        vec_set(b, i, &bv[i]);
    }

    assert(vec_dot_product(&dot, a, b));
    assert(fabs(dot - 20.0) < EPS);

    vec_destroy(a);
    vec_destroy(b);
    printf("OK\n");
}

static void test_complex_create(void)
{
    Vector *vector = vec_create(get_complex_field_info(), 3);
    Complex *first;
    Complex *second;
    Complex *third;

    printf("  test_complex_create: ");
    assert(vector != NULL);
    assert(vec_length(vector) == 3);

    first = (Complex *)vec_get(vector, 0);
    second = (Complex *)vec_get(vector, 1);
    third = (Complex *)vec_get(vector, 2);

    assert(fabs(first->real) < EPS && fabs(first->imag) < EPS);
    assert(fabs(second->real) < EPS && fabs(second->imag) < EPS);
    assert(fabs(third->real) < EPS && fabs(third->imag) < EPS);

    vec_destroy(vector);
    printf("OK\n");
}

static void test_complex_set_get(void)
{
    Vector *vector = vec_create(get_complex_field_info(), 2);
    Complex first_value = {1.0, 2.0};
    Complex second_value = {3.0, 4.0};
    Complex *first;
    Complex *second;

    printf("  test_complex_set_get: ");
    vec_set(vector, 0, &first_value);
    vec_set(vector, 1, &second_value);

    first = (Complex *)vec_get(vector, 0);
    second = (Complex *)vec_get(vector, 1);

    assert(fabs(first->real - 1.0) < EPS && fabs(first->imag - 2.0) < EPS);
    assert(fabs(second->real - 3.0) < EPS && fabs(second->imag - 4.0) < EPS);

    vec_destroy(vector);
    printf("OK\n");
}

static void test_complex_add(void)
{
    Vector *a = vec_create(get_complex_field_info(), 2);
    Vector *b = vec_create(get_complex_field_info(), 2);
    Vector *sum = vec_create(get_complex_field_info(), 2);
    Complex av[] = {{1.0, 2.0}, {3.0, 4.0}};
    Complex bv[] = {{2.0, 1.0}, {1.0, 3.0}};
    Complex *first;
    Complex *second;

    printf("  test_complex_add: ");
    for (size_t i = 0; i < 2; i++) {
        vec_set(a, i, &av[i]);
        vec_set(b, i, &bv[i]);
    }

    assert(vec_add(sum, a, b));
    first = (Complex *)vec_get(sum, 0);
    second = (Complex *)vec_get(sum, 1);

    assert(fabs(first->real - 3.0) < EPS && fabs(first->imag - 3.0) < EPS);
    assert(fabs(second->real - 4.0) < EPS && fabs(second->imag - 7.0) < EPS);

    vec_destroy(a);
    vec_destroy(b);
    vec_destroy(sum);
    printf("OK\n");
}

static void test_complex_dot(void)
{
    Vector *a = vec_create(get_complex_field_info(), 2);
    Vector *b = vec_create(get_complex_field_info(), 2);
    Complex av[] = {{1.0, 0.0}, {0.0, 1.0}};
    Complex bv[] = {{1.0, 0.0}, {0.0, 1.0}};
    Complex dot;

    printf("  test_complex_dot: ");
    for (size_t i = 0; i < 2; i++) {
        vec_set(a, i, &av[i]);
        vec_set(b, i, &bv[i]);
    }

    assert(vec_dot_product(&dot, a, b));
    assert(fabs(dot.real) < EPS && fabs(dot.imag - 0.0) < EPS);

    vec_destroy(a);
    vec_destroy(b);
    printf("OK\n");
}

static void test_errors(void)
{
    Vector *a = vec_create(get_int_field_info(), 2);
    Vector *b = vec_create(get_double_field_info(), 2);
    Vector *c = vec_create(get_int_field_info(), 1);
    Vector *sum = vec_create(get_int_field_info(), 2);
    int dot = 0;
    int x = 5;

    printf("  test_errors:\n");
    vec_set(a, 0, &x);
    vec_set(a, 1, &x);
    vec_set(b, 0, &x);
    vec_set(b, 1, &x);
    vec_set(c, 0, &x);

    printf("    Сложение разных типов: ");
    assert(!vec_add(sum, a, b));
    printf("OK\n");

    printf("    Скалярное произведение разных типов: ");
    assert(!vec_dot_product(&dot, a, b));
    printf("OK\n");

    printf("    Сложение разной длины: ");
    assert(!vec_add(sum, a, c));
    printf("OK\n");

    vec_destroy(a);
    vec_destroy(b);
    vec_destroy(c);
    vec_destroy(sum);
}

static void test_empty(void)
{
    Vector *vector;

    printf("  test_empty:\n");
    printf("    Создание вектора длины 0: ");
    vector = vec_create(get_int_field_info(), 0);
    assert(vector == NULL);
    printf("OK\n");
}

static void test_local_vector(void)
{
    Vector first;
    Vector second;
    Vector result;
    int a[] = {1, 2};
    int b[] = {3, 4};

    printf("  test_local_vector: ");
    assert(vec_init(&first, get_int_field_info(), 2));
    assert(vec_init(&second, get_int_field_info(), 2));
    assert(vec_init(&result, get_int_field_info(), 2));

    vec_set(&first, 0, &a[0]);
    vec_set(&first, 1, &a[1]);
    vec_set(&second, 0, &b[0]);
    vec_set(&second, 1, &b[1]);

    assert(vec_add(&result, &first, &second));
    assert(*(int *)vec_get(&result, 0) == 4);
    assert(*(int *)vec_get(&result, 1) == 6);

    vec_free(&first);
    vec_free(&second);
    vec_free(&result);
    printf("OK\n");
}

void run_all_tests(void)
{
    printf("\n========================================\n");
    printf("  ЗАПУСК ТЕСТОВ\n");
    printf("========================================\n");

    printf("\n--- ТЕСТЫ INT ---\n");
    test_int_create();
    test_int_set_get();
    test_int_add();
    test_int_dot();

    printf("\n--- ТЕСТЫ DOUBLE ---\n");
    test_double_create();
    test_double_set_get();
    test_double_add();
    test_double_dot();

    printf("\n--- ТЕСТЫ COMPLEX ---\n");
    test_complex_create();
    test_complex_set_get();
    test_complex_add();
    test_complex_dot();

    printf("\n--- ГРАНИЧНЫЕ СЛУЧАИ ---\n");
    test_errors();
    test_empty();
    test_local_vector();

    printf("\n========================================\n");
    printf("  ВСЕ ТЕСТЫ ПРОЙДЕНЫ УСПЕШНО!\n");
    printf("========================================\n");
}
