#ifndef SRC_DATA_DATASET_H_
#define SRC_DATA_DATASET_H_

typedef struct {
    double **x;
    int *y;
    int nb_lignes;
    int nb_colonnes;
    int nb_classes;
    char name[100];
    char **feature_names;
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

void save_dataset_csv(const Dataset *d, const char *filepath);

#endif 