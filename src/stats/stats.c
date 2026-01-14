#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "dataset.h"

double moyenne(double *v, int n) {
    double s = 0.0;
    for (int i = 0; i < n; i++) s += v[i];
    return s / n;
}

double mediane(double *v, int n) {
    double *tmp = malloc(n * sizeof(double));
    for (int i = 0; i < n; i++) tmp[i] = v[i];

    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (tmp[i] > tmp[j]) {
                double t = tmp[i];
                tmp[i] = tmp[j];
                tmp[j] = t;
            }

    double m = (n % 2 == 0) ?
        (tmp[n/2 - 1] + tmp[n/2]) / 2.0 :
        tmp[n/2];

    free(tmp);
    return m;
}

double ecart_type(double *v, int n) {
    double m = mean(v, n);
    double s = 0.0;
    for (int i = 0; i < n; i++)
        s += (v[i] - m) * (v[i] - m);
    return sqrt(s / n);
}

void dataset_stats(const Dataset *dataset) {
    for (int j = 0; j < dataset->nb_colonnes; j++) {
        double *col = malloc(dataset->nb_lignes * sizeof(double));
        for (int i = 0; i < dataset->nb_lignes; i++)
            col[i] = dataset->x[i][j];

        printf("Colonne %d : mean=%.3f median=%.3f std=%.3f\n",
               j, mean(col, dataset->nb_lignes),
               median(col, dataset->nb_lignes),
               stddev(col, dataset->nb_lignes));
        free(col);
    }
}
