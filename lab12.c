#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stddef.h>

void print_bytes(void *ptr, size_t size);
void show_move(char *name, void *start, void *next, size_t size);

int main(void)
{
    int i;
    char *pc;
    int *pi;
    double *pd;
    float PI = 3.14159f, *p1, *p2;
    int ai[2] = { 5, 10 };
    double ad[2] = { 5.5, 10.5 };
    char ac[2] = { 'A', 'B' };
    long double ald[2] = { 5.5L, 10.5L };
    unsigned short aus[2] = { 5, 10 };
    _Bool ab[2] = { 1, 0 };
    int *p_int = ai;
    double *p_double = ad;
    char *p_char = ac;
    long double *p_ld = ald;
    unsigned short *p_us = aus;
    _Bool *p_bool = ab;
    float array[10] = { 1.1f, 2.2f, 3.3f, 4.4f, 5.5f,
                        6.6f, 7.7f, 8.8f, 9.9f, 10.1f };
    float *ptr_a;
    unsigned int test = 1;
    int a = 12345;
    float b = 12345.0f;
    double c = 12345.0;

    setlocale(LC_ALL, ".UTF8");

    printf("\nЗадание 1\n");
    pc = NULL;
    pi = NULL;
    pd = NULL;
    printf("Размер указателя char*   = %lu байт\n", (unsigned long)sizeof(pc));
    printf("Размер указателя int*    = %lu байт\n", (unsigned long)sizeof(pi));
    printf("Размер указателя double* = %lu байт\n", (unsigned long)sizeof(pd));
    printf("Размер указателя одинаков для разных типов, потому что хранит адрес.\n");

    printf("\nЗадание 2\n");
    p1 = p2 = &PI;
    printf("p1 = %p, *p1 = %g\n", (void *)p1, *p1);
    printf("p2 = %p, *p2 = %g\n", (void *)p2, *p2);
    printf("Оба указателя хранят адрес одной переменной PI.\n");

    printf("\nЗадание 3\n");
    show_move("int", p_int, p_int + 1, sizeof(int));
    show_move("double", p_double, p_double + 1, sizeof(double));
    show_move("char", p_char, p_char + 1, sizeof(char));
    show_move("long double", p_ld, p_ld + 1, sizeof(long double));
    show_move("unsigned short", p_us, p_us + 1, sizeof(unsigned short));
    show_move("_Bool", p_bool, p_bool + 1, sizeof(_Bool));
    p_int++;
    printf("После p_int++ значение = %d\n", *p_int);
    p_int--;
    printf("После p_int-- значение = %d\n", *p_int);

    printf("\nЗадание 4\n");
    printf("array = %p\n", (void *)array);
    printf("&array[0] = %p\n", (void *)&array[0]);
    printf("&array = %p\n", (void *)&array);
    ptr_a = array;
    printf("\nptr_a = array: адрес = %p, значение = %.2f\n", (void *)ptr_a, *ptr_a);
    ptr_a++;
    printf("ptr_a++: адрес = %p, значение = %.2f\n", (void *)ptr_a, *ptr_a);
    ptr_a = array + 4;
    printf("ptr_a + 4: адрес = %p, значение = %.2f\n", (void *)ptr_a, *ptr_a);
    ptr_a = array + 8;
    ptr_a = ptr_a - 2;
    printf("ptr_a - 2: адрес = %p, значение = %.2f\n", (void *)ptr_a, *ptr_a);
    printf("\nПроход вперёд с шагом 2:\n");
    ptr_a = array;
    for (i = 0; i < 10; i += 2)
    {
        printf("array[%d] = %.2f\n", i, *ptr_a);
        ptr_a += 2;
    }
    printf("\nПроход назад:\n");
    ptr_a = array + 10;
    ptr_a--;
    for (i = 9; i >= 0; i--)
    {
        printf("array[%d] = %.2f\n", i, *ptr_a);
        ptr_a--;
    }

    printf("\nЗадание 5\n");
    if (*(unsigned char *)&test == 1)
        printf("Порядок байтов: Little Endian\n");
    else
        printf("Порядок байтов: Big Endian\n");
    printf("int 12345:    ");
    print_bytes(&a, sizeof(a));
    printf("float 12345:  ");
    print_bytes(&b, sizeof(b));
    printf("double 12345: ");
    print_bytes(&c, sizeof(c));
    printf("\nРазмеры: int = %lu, float = %lu, double = %lu байт\n",
           (unsigned long)sizeof(a), (unsigned long)sizeof(b), (unsigned long)sizeof(c));

    return 0;
}

void print_bytes(void *ptr, size_t size)
{
    unsigned char *p = (unsigned char *)ptr;
    size_t i;

    for (i = 0; i < size; i++)
        printf("%02X ", (unsigned)p[i]);
    printf("\n");
}

void show_move(char *name, void *start, void *next, size_t size)
{
    printf("%s:\n", name);
    printf("  до:    %p\n", start);
    printf("  после: %p\n", next);
    printf("  смещение = %ld байт, размер элемента = %lu байт\n",
           (long)((char *)next - (char *)start), (unsigned long)size);
}
