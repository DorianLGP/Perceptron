#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dataset.h"

static void shuffle(int *indices, int n) { // Mélange les indices
    for(int i = n-1; i > 0; i--) {
        int j = rand() % (i+1);
        int tmp = indices[i];
        indices[i] = indices[j]; 
        indices[j] = tmp;   
    }
}

Dataset_Split split_dataset(const Dataset *dataset, double ratio) { // Divise la partie entrainement et test
    int nb_entrainement = (int) (dataset->nb_lignes * ratio);
    int nb_test = dataset->nb_lignes - nb_entrainement;

    int *indices = malloc(dataset->nb_lignes * sizeof(int));
    for(int i = 0; i < dataset->nb_lignes; i++) {
        indices[i] = i;
    }

    shuffle(indices, dataset->nb_lignes);

    Dataset_Split split; 
    split.split_ratio = ratio;

    // -- Dataset Entraînement --
    split.entrainement.nb_lignes = nb_entrainement;
    split.entrainement.nb_colonnes = dataset->nb_colonnes;
    split.entrainement.nb_classes = dataset->nb_classes;
    strcpy(split.entrainement.name, "Entraînement");
    split.entrainement.feature_names = NULL; // On ne copie pas les noms pour simplifier la gestion mémoire
    
    split.entrainement.x = malloc(nb_entrainement * sizeof(double *));
    split.entrainement.y = malloc(nb_entrainement * sizeof(int));

    // -- Dataset Test --
    split.test.nb_lignes = nb_test;
    split.test.nb_colonnes = dataset->nb_colonnes;
    split.test.nb_classes = dataset->nb_classes;
    strcpy(split.test.name, "Test");
    split.test.feature_names = NULL;

    split.test.x = malloc(nb_test * sizeof(double *));
    split.test.y = malloc(nb_test * sizeof(int));

    // Copie des données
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

    if (dataset->x != NULL) { // Pour liberer les colonnnes
        for (int i = 0; i < dataset->nb_lignes; i++) {
            free(dataset->x[i]);
        }
        free(dataset->x);
        dataset->x = NULL;
    }

    if (dataset->y != NULL) { // Pour liberer le label
        free(dataset->y);
        dataset->y = NULL;
    }

    if (dataset->feature_names != NULL) { // Liberer les noms
        for(int j = 0; j < dataset->nb_colonnes; j++) {
            free(dataset->feature_names[j]);
        }
        free(dataset->feature_names);
        dataset->feature_names = NULL;
    }

    dataset->nb_lignes = 0;
    dataset->nb_colonnes = 0;
}

void print_dataset(const Dataset *dataset) { // Afficher le dataset
    for (int i = 0; i < dataset->nb_lignes; i++) {
        printf("Echantillon %d : ",i + 1);
        for (int j = 0; j < dataset->nb_colonnes; j++)
            printf("%.2f ", dataset->x[i][j]);
        printf("-> %d\n", dataset->y[i]);
    }
    printf("\n");
}


void save_dataset_csv(const Dataset *d, const char *filepath) { // Sauvegarder le dataset
    FILE *f = fopen(filepath, "w");
    if (!f) { 
        perror("Erreur sauvegarde CSV"); 
        return; 
    }

    if (d->feature_names) { // On vérifie s'il y'a une entête
        for (int j = 0; j < d->nb_colonnes; j++) fprintf(f, "%s,", d->feature_names[j]);
        fprintf(f, "label\n");
    }

    // Insertion des données  
    for (int i = 0; i < d->nb_lignes; i++) {
        for (int j = 0; j < d->nb_colonnes; j++) fprintf(f, "%.4f,", d->x[i][j]);
        fprintf(f, "%d\n", d->y[i]);
    }
    fclose(f);
    printf("-> Fichier sauvegarde : %s\n", filepath);
}