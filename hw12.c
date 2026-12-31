#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stddef.h>

size_t size_type(size_t value);

int main(void)
{
    setlocale(LC_ALL, ".UTF8");
    printf("Размер типа size_t = %lu байт\n", (unsigned long)size_type((size_t)-1));
    return 0;
}

size_t size_type(size_t value)
{
    size_t count = 0;

    while (value != 0)
    {
        value >>= 8;
        count++;
    }

    return count;
}
