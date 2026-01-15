#ifndef STATS_H
#define STATS_H
#include "src/data/dataset.h"

double moyenne(double *valeurs, int n);

double mediane(double *valeurs, int n);

double ecart_type(double *valeurs, int n);

void dataset_stats(const Dataset *dataset);

#endif