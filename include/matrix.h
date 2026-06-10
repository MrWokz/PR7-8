#ifndef MATRIX_H
#define MATRIX_H

#define MAT_MAX 10

typedef struct {
    double data[MAT_MAX][MAT_MAX];
    int rows, cols;
} Matrix;

Matrix mat_create(int rows, int cols);
Matrix mat_identity(int n);
Matrix mat_add(Matrix a, Matrix b);
Matrix mat_sub(Matrix a, Matrix b);
Matrix mat_mul(Matrix a, Matrix b);
Matrix mat_transpose(Matrix m);
double mat_determinant(Matrix m);
Matrix mat_scalar_mul(Matrix m, double s);
void   mat_print(Matrix m);

#endif