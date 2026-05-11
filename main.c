#include "types.h"
#include "vector.h"
#include <stdio.h>
#include <stdlib.h>

void run_all_tests(void);

static const FieldInfo *select_type(void)
{
    int choice;

    printf("  Выберите тип:\n");
    printf("  1. int\n");
    printf("  2. double\n");
    printf("  3. complex\n");
    printf("  > ");

    if (scanf("%d", &choice) != 1) {
        return NULL;
    }

    if (choice == 1) {
        return get_int_field_info();
    }
    if (choice == 2) {
        return get_double_field_info();
    }
    if (choice == 3) {
        return get_complex_field_info();
    }

    return NULL;
}

static Vector *input_vector(void)
{
    const FieldInfo *field_info = select_type();
    size_t length;
    Vector *vector;

    if (field_info == NULL) {
        printf("  Неверный тип\n");
        return NULL;
    }

    printf("  Длина вектора: ");
    if (scanf("%zu", &length) != 1 || length == 0) {
        printf("  Некорректная длина\n");
        return NULL;
    }

    vector = vec_create(field_info, length);
    if (vector == NULL) {
        printf("  Не удалось создать вектор\n");
        return NULL;
    }

    if (!vec_input(vector)) {
        printf("  Ошибка ввода элементов\n");
        vec_destroy(vector);
        return NULL;
    }

    return vector;
}

static void print_vectors(const Vector *a, const Vector *b)
{
    printf("  Вектор 1: ");
    vec_print(a);
    printf("\n");

    printf("  Вектор 2: ");
    vec_print(b);
    printf("\n");
}

static void print_sum(const Vector *a, const Vector *b)
{
    Vector *sum;

    if (a == NULL || b == NULL) {
        printf("  Создайте оба вектора!\n");
        return;
    }

    sum = vec_create(a->field_info, vec_length(a));
    if (sum == NULL) {
        printf("  Не удалось создать результирующий вектор\n");
        return;
    }

    if (!vec_add(sum, a, b)) {
        vec_destroy(sum);
        return;
    }

    vec_print(a);
    printf(" + ");
    vec_print(b);
    printf(" = ");
    vec_print(sum);
    printf("\n");

    vec_destroy(sum);
}

static void print_dot_product(const Vector *a, const Vector *b)
{
    void *result;

    if (a == NULL || b == NULL) {
        printf("  Создайте оба вектора!\n");
        return;
    }

    result = malloc(a->field_info->element_size);
    if (result == NULL) {
        printf("  Не удалось выделить память\n");
        return;
    }

    if (!vec_dot_product(result, a, b)) {
        free(result);
        return;
    }

    vec_print(a);
    printf(" . ");
    vec_print(b);
    printf(" = ");
    a->field_info->print(result);
    printf("\n");

    free(result);
}

static void print_menu(void)
{
    printf("\n==============================\n");
    printf("  МЕНЮ\n");
    printf("  1. Создать вектор 1\n");
    printf("  2. Создать вектор 2\n");
    printf("  3. Показать векторы\n");
    printf("  4. Сложить векторы\n");
    printf("  5. Скалярное произведение\n");
    printf("  6. Запустить тесты\n");
    printf("  7. Выход\n");
    printf("  > ");
}

static void run_menu(void)
{
    Vector *a = NULL;
    Vector *b = NULL;
    int running = 1;

    while (running) {
        int command;

        print_menu();
        if (scanf("%d", &command) != 1) {
           printf("  Неверный ввод\n");
            while (getchar()!='\n');
            continue;
        }

        switch (command) {
        case 1:
            vec_destroy(a);
            a = input_vector();
            if (a != NULL) {
                printf("  Вектор 1: ");
                vec_print(a);
                printf("\n");
            }
            break;
        case 2:
            vec_destroy(b);
            b = input_vector();
            if (b != NULL) {
                printf("  Вектор 2: ");
                vec_print(b);
                printf("\n");
            }
            break;
        case 3:
            print_vectors(a, b);
            break;
        case 4:
            print_sum(a, b);
            break;
        case 5:
            print_dot_product(a, b);
            break;
        case 6:
            run_all_tests();
            break;
        case 7:
            running = 0;
            break;
        default:
            printf("  Неверный выбор\n");
        }
    }

    vec_destroy(a);
    vec_destroy(b);
}

int main(void)
{
    printf("\n========================================\n");
    printf("  ЛР N1 | Полиморфный вектор\n");
    printf("========================================\n");
    run_menu();
    return 0;
}
