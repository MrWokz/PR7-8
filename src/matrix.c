#include "matrix.h"
#include <stdio.h>
#include <math.h>

Matrix mat_create(int rows, int cols) {
    Matrix m;
    m.rows = (rows > MAT_MAX) ? MAT_MAX : rows;
    m.cols = (cols > MAT_MAX) ? MAT_MAX : cols;
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            m.data[i][j] = 0.0;
        }
    }
    return m;
}

Matrix mat_identity(int n) {
    Matrix m = mat_create(n, n);
    for (int i = 0; i < m.rows; i++) {
        m.data[i][i] = 1.0;
    }
    return m;
}

Matrix mat_add(Matrix a, Matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        fprintf(stderr, "Помилка: Розмірності матриць не збігаються для додавання (%dx%d та %dx%d).\n", 
                a.rows, a.cols, b.rows, b.cols);
        return mat_create(0, 0);
    }
    Matrix res = mat_create(a.rows, a.cols);
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            res.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    return res;
}

Matrix mat_sub(Matrix a, Matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        fprintf(stderr, "Помилка: Розмірності матриць не збігаються.\n");
        return mat_create(0, 0);
    }
    Matrix res = mat_create(a.rows, a.cols);
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            res.data[i][j] = a.data[i][j] - b.data[i][j];
        }
    }
    return res;
}

Matrix mat_mul(Matrix a, Matrix b) {
    if (a.cols != b.rows) {
        fprintf(stderr, "Помилка: Матриці неможливо помножити (%dx%d та %dx%d).\n", 
                a.rows, a.cols, b.rows, b.cols);
        return mat_create(0, 0);
    }
    Matrix res = mat_create(a.rows, b.cols);
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            res.data[i][j] = 0.0;
            for (int k = 0; k < a.cols; k++) {
                res.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }
    return res;
}

Matrix mat_transpose(Matrix m) {
    Matrix res = mat_create(m.cols, m.rows);
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            res.data[j][i] = m.data[i][j];
        }
    }
    return res;
}

double mat_determinant(Matrix m) {
    if (m.rows != m.cols) {
        fprintf(stderr, "Помилка: Матриця має бути квадратною.\n");
        return 0.0;
    }
    int n = m.rows;
    if (n == 0) return 0.0;
    if (n == 1) return m.data[0][0];
    if (n == 2) return m.data[0][0] * m.data[1][1] - m.data[0][1] * m.data[1][0];

    double det = 0.0;
    Matrix sub = mat_create(n - 1, n - 1);

    for (int f = 0; f < n; f++) {
        int subi = 0;
        for (int i = 1; i < n; i++) {
            int subj = 0;
            for (int j = 0; j < n; j++) {
                if (j == f) continue;
                sub.data[subi][subj] = m.data[i][j];
                subj++;
            }
            subi++;
        }
        double sub_det = mat_determinant(sub);
        if (f % 2 == 0) {
            det += m.data[0][f] * sub_det;
        } else {
            det -= m.data[0][f] * sub_det;
        }
    }
    return det;
}

Matrix mat_scalar_mul(Matrix m, double s) {
    Matrix res = mat_create(m.rows, m.cols);
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            res.data[i][j] = m.data[i][j] * s;
        }
    }
    return res;
}

void mat_print(Matrix m) {
    for (int i = 0; i < m.rows; i++) {
        printf("[ ");
        for (int j = 0; j < m.cols; j++) {
            printf("%8.4f ", m.data[i][j]);
        }
        printf("]\n");
    }
}