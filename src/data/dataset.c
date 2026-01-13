#include <stdlib.h>
#include <string.h>
#include "dataset.h"

static void shuffle(int *indices, int n) {
    for(int i = n-1; i > 0; i--) {
        int j = rand() %(i+1);
        int tmp = indices[i];
        indices[i] = indices[j]; 
        indices[j] = tmp;   
    }
}

Dataset_Split split_dataset(const Dataset *dataset, double ratio) {
    int nb_entrainement = (int) (dataset->nb_lignes * ratio);
    int nb_test = dataset->nb_lignes - nb_test;

    int *indices = malloc(dataset->nb_lignes * sizeof(int));
    for(int i = 0; i < dataset->nb_lignes; i++) {
        indices[i] = i;
    }

    shuffle(indices, dataset->nb_lignes);

    Dataset_Split split; 
    split.split_ratio = ratio;

    split.entrainement.nb_lignes = nb_entrainement;
    split.entrainement.nb_colonnes = dataset->nb_colonnes;
    split.entrainement.x = malloc(nb_entrainement * sizeof(double *));
    split.entrainement.y = malloc(nb_entrainement * sizeof(int));

    split.test.nb_lignes = nb_test;
    split.test.nb_colonnes = dataset->nb_colonnes;
    split.test.x = malloc(nb_test * sizeof(double *));
    split.test.y = malloc(nb_test * sizeof(int));

    for(int i = 0; i < nb_entrainement; i++) {
        int val = indices[i];
        split.entrainement.x[i] = malloc(dataset->nb_colonnes * sizeof(double));
        memcpy(split.entrainement.x[i], dataset->x[val], dataset->nb_colonnes * sizeof(double));
        split.entrainement.y[i] = dataset->y[val];
    }

    for (int i = 0; i < nb_test; i++) {
        int val = indices[nb_entrainement + i];
        split.test.x[i] = malloc(dataset->nb_lignes * sizeof(double));
        memcpy(split.test.x[i], dataset->x[val], dataset->nb_colonnes * sizeof(double));
        split.test.y[i] = dataset->y[val];
    }
    
    free(indices);
    return split;
}