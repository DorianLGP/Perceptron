#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "src/data/dataset.h"

#define MAX_LIGNE 1024
#define MAX_LABELS 50

Dataset load_csv(const char *filepath, const char *name) {
    FILE *fichier = fopen(filepath, "r");
    if (!fichier) {
        perror("Erreur ouverture fichier CSV");
        Dataset vide = {0};
        return vide;
    }

    char ligne[MAX_LIGNE];
    char header_copy[MAX_LIGNE];

    int nb_lignes = 0;
    int nb_colonnes = 0;

    // Lecture de l'en-tête
    if (fgets(ligne, MAX_LIGNE, fichier)) {
        snprintf(header_copy, sizeof(header_copy), "%s", ligne);
        header_copy[strcspn(header_copy, "\r\n")] = 0;

        char *ptr = strtok(ligne, ",");
        while (ptr) {
            nb_colonnes++;
            ptr = strtok(NULL, ",");
        }
        nb_colonnes--;  // On retire la colonne Label
    }

    // Compter les lignes
    while (fgets(ligne, MAX_LIGNE, fichier)) {
        nb_lignes++;
    }

    rewind(fichier);

    // Allocation
    Dataset dataset;
    snprintf(dataset.name, sizeof(dataset.name), "%s", name);
    dataset.nb_colonnes = nb_colonnes;
    dataset.nb_lignes = nb_lignes;
    dataset.x = malloc(nb_lignes * sizeof(double *));
    dataset.y = malloc(nb_lignes * sizeof(int));
    dataset.feature_names = malloc(nb_colonnes * sizeof(char *));

    // Noms de colonnes
    char *token_name = strtok(header_copy, ",");
    for (int j = 0; j < nb_colonnes; j++) {
        if (token_name) {
            dataset.feature_names[j] = malloc(strlen(token_name) + 1);
            snprintf(dataset.feature_names[j], strlen(token_name) + 1, "%s", token_name);
            token_name = strtok(NULL, ",");
        } else {
            dataset.feature_names[j] = malloc(8);
            snprintf(dataset.feature_names[j], 8, "Inconnu");
        }
    }

    // Chargement des données
    char labels_connus[MAX_LABELS][50];
    int nb_labels_trouves = 0;

    fgets(ligne, MAX_LIGNE, fichier);  // Skip header

    for (int i = 0; i < nb_lignes; i++) {
        if (fgets(ligne, MAX_LIGNE, fichier)) {
            ligne[strcspn(ligne, "\r\n")] = 0;
            dataset.x[i] = malloc(nb_colonnes * sizeof(double));
            char *strToken = strtok(ligne, ",");

            for (int j = 0; j < nb_colonnes; j++) {
                if (strToken) {
                    dataset.x[i][j] = atof(strToken);
                    strToken = strtok(NULL, ",");
                }
            }

            if (strToken) {
                int id_trouve = -1;
                for (int k = 0; k < nb_labels_trouves; k++) {
                    if (strcmp(labels_connus[k], strToken) == 0) {
                        id_trouve = k;
                        break;
                    }
                }

                if (id_trouve == -1 && nb_labels_trouves < MAX_LABELS) {
                    snprintf(labels_connus[nb_labels_trouves], 50, "%s", strToken);
                    id_trouve = nb_labels_trouves;
                    nb_labels_trouves++;
                }
                dataset.y[i] = id_trouve;
            }
        }
    }

    dataset.nb_classes = nb_labels_trouves;
    fclose(fichier);
    return dataset;
}

static void shuffle(int *indices, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = indices[i];
        indices[i] = indices[j];
        indices[j] = tmp;
    }
}

Dataset_Split split_dataset(const Dataset *dataset, double ratio) {
    int nb_entrainement = (int)(dataset->nb_lignes * ratio);
    int nb_test = dataset->nb_lignes - nb_entrainement;

    int *indices = malloc(dataset->nb_lignes * sizeof(int));
    for (int i = 0; i < dataset->nb_lignes; i++) {
        indices[i] = i;
    }

    shuffle(indices, dataset->nb_lignes);

    Dataset_Split split;
    split.split_ratio = ratio;

    // Entraînement
    split.entrainement.nb_lignes = nb_entrainement;
    split.entrainement.nb_colonnes = dataset->nb_colonnes;
    split.entrainement.nb_classes = dataset->nb_classes;
    snprintf(split.entrainement.name, sizeof(split.entrainement.name), "Entraînement");
    split.entrainement.feature_names = NULL;
    split.entrainement.x = malloc(nb_entrainement * sizeof(double *));
    split.entrainement.y = malloc(nb_entrainement * sizeof(int));

    // Test
    split.test.nb_lignes = nb_test;
    split.test.nb_colonnes = dataset->nb_colonnes;
    split.test.nb_classes = dataset->nb_classes;
    snprintf(split.test.name, sizeof(split.test.name), "Test");
    split.test.feature_names = NULL;
    split.test.x = malloc(nb_test * sizeof(double *));
    split.test.y = malloc(nb_test * sizeof(int));

    // Copie
    for (int i = 0; i < nb_entrainement; i++) {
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

    if (dataset->feature_names != NULL) {
        for (int j = 0; j < dataset->nb_colonnes; j++) {
            free(dataset->feature_names[j]);
        }
        free(dataset->feature_names);
        dataset->feature_names = NULL;
    }

    dataset->nb_lignes = 0;
    dataset->nb_colonnes = 0;
}

void print_dataset(const Dataset *dataset) {
    for (int i = 0; i < dataset->nb_lignes; i++) {
        printf("Echantillon %d : ", i + 1);
        for (int j = 0; j < dataset->nb_colonnes; j++)
            printf("%.2f ", dataset->x[i][j]);
        printf("-> %d\n", dataset->y[i]);
    }
    printf("\n");
}

void save_dataset_csv(const Dataset *d, const char *filepath) {
    FILE *f = fopen(filepath, "w");
    if (!f) {
        perror("Erreur sauvegarde CSV");
        return;
    }

    if (d->feature_names) {
        for (int j = 0; j < d->nb_colonnes; j++) fprintf(f, "%s,", d->feature_names[j]);
        fprintf(f, "label\n");
    }

    for (int i = 0; i < d->nb_lignes; i++) {
        for (int j = 0; j < d->nb_colonnes; j++) fprintf(f, "%.4f,", d->x[i][j]);
        fprintf(f, "%d\n", d->y[i]);
    }
    fclose(f);
    printf("-> Fichier sauvegarde : %s\n", filepath);
}