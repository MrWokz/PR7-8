#include <stdio.h>
#include "mathlib.h"

int main(void) {
    printf("=========================================\n");
    printf("   ДЕМОНСТРАЦІЯ РОБОТИ БІБЛІОТЕКИ MATHLIB\n");
    printf("=========================================\n\n");

    // 1. Демонстрація векторів
    printf("--- Модуль Векторів ---\n");
    Vec3 a = vec3_create(1.0, 2.0, 3.0);
    Vec3 b = vec3_create(4.0, 5.0, 6.0);
    
    printf("Вектор A: "); vec3_print(a);
    printf("Вектор B: "); vec3_print(b);
    
    Vec3 sum = vec3_add(a, b);
    printf("Сума A + B: "); vec3_print(sum);
    
    double dot = vec3_dot(a, b);
    printf("Скалярний добуток A * B = %.2f\n", dot);
    
    Vec3 cross = vec3_cross(a, b);
    printf("Векторний добуток A x B: "); vec3_print(cross);
    printf("\n");

    // 2. Демонстрація матриць
    printf("--- Модуль Матриць ---\n");
    Matrix m = mat_identity(3);
    m.data[0][1] = 2.0;
    m.data[1][0] = -1.0;
    m.data[2][2] = 5.0;
    
    printf("Матриця M (3x3):\n");
    mat_print(m);
    
    double det = mat_determinant(m);
    printf("Визначник матриці M = %.2f\n\n", det);

    // 3. Демонстрація статистики
    printf("--- Модуль Статистики ---\n");
    double data[] = {12.0, 15.0, 10.0, 25.0, 30.0, 18.0, 15.0};
    int n = sizeof(data) / sizeof(data[0]);
    
    stats_summary(data, n);
    printf("=========================================\n");

    return 0;
}