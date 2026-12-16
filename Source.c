#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <stddef.h>

// Функция побайтового вывода любого типа (Задание 5)
void printBytes(void* ptr, int size) {
    unsigned char* p = (unsigned char*)ptr;
    for (int i = 0; i < size; i++) {
        printf("%02X ", p[i]);
    }
    printf("\n");
}

#define razmerchik(type) do { \
    type *p1 = NULL; \
    type *p2 = p1 + 1; \
    printf("%-20s = %d байт\n", #type, (int)((char*)p2 - (char*)p1)); \
} while(0)

int main() {
    setlocale(LC_ALL, ".UTF8");

    // =========================================================
    // ЗАДАНИЕ 1. Размер памяти под указатели и значения
    // =========================================================
    printf("=== ЗАДАНИЕ 1 ===\n");
    char c = 'A';
    int i = 10;
    double d = 3.14;

    char* pc = &c;
    int* pi = &i;
    double* pd = &d;

    printf("Размер указателя char*:   %zu байт (значение: %zu)\n", sizeof(pc), sizeof(c));
    printf("Размер указателя int*:    %zu байт (значение: %zu)\n", sizeof(pi), sizeof(i));
    printf("Размер указателя double*: %zu байт (значение: %zu)\n", sizeof(pd), sizeof(d));
    printf("Вывод: под все указатели выделяется одинаковый объем памяти (размер адреса ОС).\n\n");


    // =========================================================
    // ЗАДАНИЕ 2. Анализ кода с p1 и p2
    // =========================================================
    printf("=== ЗАДАНИЕ 2 ===\n");
    float PI = 3.14159f, * p1, * p2;
    p1 = p2 = &PI;

    printf("По адресу p1=%p хранится *p1=%g\n", (void*)p1, *p1);
    printf("По адресу p2=%p хранится *p2=%g\n", (void*)p2, *p2);
    printf("Вывод: оба указателя ссылаются на одну переменную PI, адреса и значения совпадают.\n\n");


    // =========================================================
    // ЗАДАНИЕ 3. Инкремент/декремент указателя
    // =========================================================
    printf("=== ЗАДАНИЕ 3 ===\n");
    int* pa, x = 5;
    pa = &x;

    printf("Исходно: адрес pa=%p, значение *pa=%d\n", (void*)pa, *pa);
    int* pa_old = pa;
    pa++;
    printf("После pa++: адрес pa=%p, сдвиг = %d байт\n", (void*)pa, (int)((char*)pa - (char*)pa_old));
    pa--;
    printf("После pa--: адрес pa=%p (вернулись обратно)\n\n", (void*)pa);

    double* pd1 = &d, * pd2 = pd1 + 1;
    char* pc1 = &c, * pc2 = pc1 + 1;
    long double ld = 1.5L, * pld1 = &ld, * pld2 = pld1 + 1;
    short sh = 2, * psh1 = &sh, * psh2 = psh1 + 1;
    unsigned int ui = 3, * pui1 = &ui, * pui2 = pui1 + 1;
    _Bool b = 1, * pb1 = &b, * pb2 = pb1 + 1;

    printf("Сдвиг указателя на 1 для разных типов:\n");
    printf("double*       : %d байт\n", (int)((char*)pd2 - (char*)pd1));
    printf("char*         : %d байт\n", (int)((char*)pc2 - (char*)pc1));
    printf("long double*  : %d байт\n", (int)((char*)pld2 - (char*)pld1));
    printf("short*        : %d байт\n", (int)((char*)psh2 - (char*)psh1));
    printf("unsigned int* : %d байт\n", (int)((char*)pui2 - (char*)pui1));
    printf("_Bool*        : %d байт\n\n", (int)((char*)pb2 - (char*)pb1));


    // =========================================================
    // ЗАДАНИЕ 4. Перемещение по массиву с помощью указателя
    // =========================================================
    printf("=== ЗАДАНИЕ 4 ===\n");
    float array[10] = { 1.1f, 2.2f, 3.3f, 4.4f, 5.5f, 6.6f, 7.7f, 8.8f, 9.9f, 10.0f };

    printf("array     = %p\n", (void*)array);
    printf("&array[0] = %p\n", (void*)&array[0]);
    printf("&array    = %p\n", (void*)&array);
    printf("Имя массива совпадает с адресом первого элемента.\n\n");

    float* ptr_a = array;
    printf("Старт: ptr_a=%p, *ptr_a=%.1f\n", (void*)ptr_a, *ptr_a);
    ptr_a++;
    printf("После ptr_a++: ptr_a=%p, *ptr_a=%.1f\n", (void*)ptr_a, *ptr_a);
    ptr_a = ptr_a + 4;
    printf("После ptr_a+4: ptr_a=%p, *ptr_a=%.1f\n", (void*)ptr_a, *ptr_a);
    ptr_a = ptr_a - 2;
    printf("После ptr_a-2: ptr_a=%p, *ptr_a=%.1f\n\n", (void*)ptr_a, *ptr_a);

    printf("Проход вперед с шагом 2:\n");
    for (ptr_a = array; ptr_a < array + 10; ptr_a += 2) {
        printf("%.1f ", *ptr_a);
    }
    printf("\n\n");

    printf("Проход назад с конца массива:\n");
    ptr_a = array + 9;
    for (int k = 0; k < 10; k++) {
        printf("%.1f ", *ptr_a);
        ptr_a--;
    }
    printf("\n\n");


    // =========================================================
    // ЗАДАНИЕ 5. Побайтовый вывод и порядок байтов
    // =========================================================
    printf("=== ЗАДАНИЕ 5 ===\n");
    int val = 0x12345678;
    printf("Байты числа 0x12345678 (младший адрес -> старший):\n");
    printBytes(&val, sizeof(val));
    printf("Вывод: Little-Endian (младший байт 78 идет первым).\n\n");

    int iNum = 12345;
    float fNum = 12345.0f;
    double dNum = 12345.0;
    printf("Байты 12345 в int    : "); printBytes(&iNum, sizeof(iNum));
    printf("Байты 12345 в float  : "); printBytes(&fNum, sizeof(fNum));
    printf("Байты 12345 в double : "); printBytes(&dNum, sizeof(dNum));
    printf("Форматы хранения в памяти разные (целое и IEEE 754).\n\n");


    // =========================================================
    // ДОМАШНЕЕ ЗАДАНИЕ
    // =========================================================
    printf("=== ДОМАШНЕЕ ЗАДАНИЕ ===\n");
    razmerchik(char);
    razmerchik(short int);
    razmerchik(unsigned short int);
    razmerchik(int);
    razmerchik(unsigned char);
    razmerchik(wchar_t);
    razmerchik(long long int);
    razmerchik(size_t);
    razmerchik(float);
    razmerchik(double);
    razmerchik(signed int);

    return 0;
}