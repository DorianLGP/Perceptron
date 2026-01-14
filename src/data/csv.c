#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dataset.h"

#define MAX_LIGNE 1024
#define MAX_LABELS 50

Dataset load_csv(const char *filepath, const char *name) {
    FILE *fichier = fopen(filepath, "r");
    if(!fichier) {
        perror("Erreur ouverture fichier CSV");
        exit(EXIT_FAILURE);
    }

    char ligne[MAX_LIGNE];
    int nb_lignes = 0;
    int nb_colonnes = 0;

    // Détection structure
    if(fgets(ligne, MAX_LIGNE, fichier)) {
        char *ptr = strtok(ligne, ",");
        while(ptr) {
            nb_colonnes++;
            ptr = strtok(NULL, ",");
        }
        nb_colonnes--; // Le label est la dernière colonne
    }

    while(fgets(ligne, MAX_LIGNE, fichier)) nb_lignes++;
    
    rewind(fichier);

    // Allocation
    Dataset dataset;
    strcpy(dataset.name, name);
    dataset.nb_colonnes = nb_colonnes;
    dataset.nb_lignes = nb_lignes; 
    dataset.x = malloc(nb_lignes * sizeof(double *));
    dataset.y = malloc(nb_lignes * sizeof(int));

    // Lecture
    char labels_connus[MAX_LABELS][50];
    int nb_labels_trouves = 0;

    fgets(ligne, MAX_LIGNE, fichier); // Skip l'entête

    for(int i = 0; i < nb_lignes; i++) {
        if(fgets(ligne, MAX_LIGNE, fichier)) {
            ligne[strcspn(ligne, "\r\n")] = 0; // Nettoyage de la ligne
            dataset.x[i] = malloc(nb_colonnes * sizeof(double));
            
            char *token = strtok(ligne, ",");
            for(int j = 0; j < nb_colonnes; j++) {
                if(token) {
                    dataset.x[i][j] = atof(token);
                    token = strtok(NULL, ",");
                }
            }

            // Gestion Label
            if(token) {
                int id = -1;
                for(int k = 0; k < nb_labels_trouves; k++) {
                    if(strcmp(labels_connus[k], token) == 0) {
                        id = k;
                        break;
                    }
                }
                if(id == -1 && nb_labels_trouves < MAX_LABELS) {
                    strcpy(labels_connus[nb_labels_trouves], token);
                    id = nb_labels_trouves;
                    nb_labels_trouves++;
                    printf("Label trouve: %s -> ID %d\n", token, id);
                }
                dataset.y[i] = id;
            }
        }
    }

    dataset.nb_classes = nb_labels_trouves; 
    fclose(fichier);
    return dataset;
}