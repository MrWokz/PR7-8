#include "stats.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static void bubble_sort(double *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                double temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

double stats_mean(const double *data, int n) {
    if (n <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < n; i++) sum += data[i];
    return sum / n;
}

double stats_median(const double *data, int n) {
    if (n <= 0) return 0.0;
    
    double *copy = (double *)malloc(n * sizeof(double));
    for (int i = 0; i < n; i++) copy[i] = data[i];
    
    bubble_sort(copy, n);
    
    double median;
    if (n % 2 == 0) {
        median = (copy[n / 2 - 1] + copy[n / 2]) / 2.0;
    } else {
        median = copy[n / 2];
    }
    
    free(copy);
    return median;
}

double stats_variance(const double *data, int n) {
    if (n <= 0) return 0.0;
    double mean = stats_mean(data, n);
    double sum_sq_diff = 0.0;
    for (int i = 0; i < n; i++) {
        double diff = data[i] - mean;
        sum_sq_diff += diff * diff;
    }
    return sum_sq_diff / n;
}

double stats_stddev(const double *data, int n) {
    return sqrt(stats_variance(data, n));
}

double stats_min(const double *data, int n) {
    if (n <= 0) return 0.0;
    double min_val = data[0];
    for (int i = 1; i < n; i++) {
        if (data[i] < min_val) min_val = data[i];
    }
    return min_val;
}

double stats_max(const double *data, int n) {
    if (n <= 0) return 0.0;
    double max_val = data[0];
    for (int i = 1; i < n; i++) {
        if (data[i] > max_val) max_val = data[i];
    }
    return max_val;
}

void stats_summary(const double *data, int n) {
    printf("--- Статистичний звіт (N = %d) ---\n", n);
    printf("Мінімум:    %.4f\n", stats_min(data, n));
    printf("Максимум:   %.4f\n", stats_max(data, n));
    printf("Середнє:    %.4f\n", stats_mean(data, n));
    printf("Медіана:    %.4f\n", stats_median(data, n));
    printf("Дисперсія:  %.4f\n", stats_variance(data, n));
    printf("Ср. квадр.: %.4f\n", stats_stddev(data, n));
}