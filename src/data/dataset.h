#ifndef DATASET_H
#define DATASET_H

typedef struct {
    double **x;
    char *y;
    int nb_lignes;
    int nb_colonnes;
    int nb_classes;
    char name[100];
} Dataset;

typedef struct {
    Dataset entrainement;
    Dataset test;
    double split_ratio;
} Dataset_Split;

Dataset load_csv(const char *filepath, const char *name);

Dataset_Split split_dataset(const Dataset *dataset, double ratio);

void free_dataset(Dataset *dataset);

void print_dataset(const Dataset *dataset);

#endif