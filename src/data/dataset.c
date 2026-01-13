#include <stdio.h>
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
    int nb_test = dataset->nb_lignes - nb_entrainement;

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
        split.test.x[i] = malloc(dataset->nb_colonnes * sizeof(double));
        memcpy(split.test.x[i], dataset->x[val], dataset->nb_colonnes * sizeof(double));
        split.test.y[i] = dataset->y[val];
    }
    
    free(indices);
    return split;
}

void free_dataset(Dataset *dataset) {
    if (dataset == NULL) return;

    if (dataset->x != NULL) {
        for (int i = 0; i < dataset->nb_lignes; i++) {
            free(dataset->x[i]);
        }
        
        free(dataset->x);
        dataset->x = NULL;
    }

    if (dataset->y != NULL) {
        free(dataset->y);
        dataset->y = NULL;
    }

    dataset->nb_lignes = 0;
    dataset->nb_colonnes = 0;
}

void print_dataset(const Dataset *dataset) {
    printf("Dataset : %s\n", dataset->name);
    printf("%d lignes et %d colonnes\n", dataset->nb_lignes, dataset->nb_colonnes);

    for(int i = 0; i < dataset->nb_lignes; i++) {
        printf("Echantilllon %d :", i);
        for(int j = 0; j < dataset->nb_colonnes; j++) {
            printf("%.2f ", dataset->x[i][j]);
        }
        printf("-> Label : %d\n", dataset->y[i]);
    }
}