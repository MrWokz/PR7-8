#include <stdio.h>
#include <math.h>
#include <string.h>
#include "vector.h"
#include "matrix.h"
#include "stats.h"

static int tests_passed = 0, tests_failed = 0;

#define ASSERT_NEAR(val, expected, eps, msg) do { \
    if (fabs((val) - (expected)) < (eps)) { tests_passed++; } \
    else { tests_failed++; printf("FAIL: %s: got %f, expected %f\n", msg, val, expected); } \
} while(0)

void test_vector(void) {
    printf("--- Тести вектор ---\n");
    Vec3 a = vec3_create(1, 2, 3);
    Vec3 b = vec3_create(4, 5, 6);

    Vec3 sum = vec3_add(a, b);
    ASSERT_NEAR(sum.x, 5.0, 1e-9, "vec3_add.x");
    ASSERT_NEAR(sum.y, 7.0, 1e-9, "vec3_add.y");
    ASSERT_NEAR(sum.z, 9.0, 1e-9, "vec3_add.z");

    ASSERT_NEAR(vec3_dot(a, b), 32.0, 1e-9, "vec3_dot");
    ASSERT_NEAR(vec3_length(vec3_create(3, 4, 0)), 5.0, 1e-9, "vec3_length");

    Vec3 n = vec3_normalize(vec3_create(0, 0, 5));
    ASSERT_NEAR(vec3_length(n), 1.0, 1e-9, "vec3_normalize");
}

void test_matrix(void) {
    printf("--- Тести матриці ---\n");
    Matrix I = mat_identity(3);
    ASSERT_NEAR(mat_determinant(I), 1.0, 1e-9, "det(I)");

    Matrix A = mat_create(2, 2);
    A.data[0][0] = 1; A.data[0][1] = 2;
    A.data[1][0] = 3; A.data[1][1] = 4;
    ASSERT_NEAR(mat_determinant(A), -2.0, 1e-9, "det(2x2)");

    Matrix B = mat_transpose(A);
    ASSERT_NEAR(B.data[0][1], 3.0, 1e-9, "transpose");
}

void test_stats(void) {
    printf("--- Тести статистика ---\n");
    double data[] = {2, 4, 4, 4, 5, 5, 7, 9};
    int n = 8;

    ASSERT_NEAR(stats_mean(data, n), 5.0, 1e-9, "mean");
    ASSERT_NEAR(stats_min(data, n), 2.0, 1e-9, "min");
    ASSERT_NEAR(stats_max(data, n), 9.0, 1e-9, "max");
    ASSERT_NEAR(stats_median(data, n), 4.5, 1e-9, "median");
}

int main(void) {
    test_vector();
    test_matrix();
    test_stats();

    printf("\n==============================\n");
    printf("Пройдено тестів: %d, Провалено: %d\n", tests_passed, tests_failed);
    return tests_failed > 0 ? 1 : 0;
}