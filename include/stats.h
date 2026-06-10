#ifndef STATS_H
#define STATS_H

double stats_mean(const double *data, int n);
double stats_median(const double *data, int n);
double stats_variance(const double *data, int n);
double stats_stddev(const double *data, int n);
double stats_min(const double *data, int n);
double stats_max(const double *data, int n);
void   stats_summary(const double *data, int n);

#endif