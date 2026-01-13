#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dataset.h"

#define MAX_LIGNE 100

Dataset load_csv(const char *filepath, const char *name) {
    // Ouverture du fichier CSV 
    FILE *fichier = fopen(filepath, "r");
    
    if(!fichier) {
        perror("Erreur ouverture fichier CSV");
        exit(EXIT_FAILURE);


    }

    char ligne[MAX_LIGNE];
    int nb_lignes = 0;
    int nb_colonnes = 0;

    // Compter les lignes et les colonnes 
    fgets(ligne, MAX_LIGNE, fichier);
    char *strToken = strtok(ligne, ",");
    while(strToken) {
        nb_colonnes++;
        strToken = strtok(NULL, ",");
    }
    nb_colonnes--; // On enleve 1 car le label est la sortie  

    while(fgets(ligne, MAX_LIGNE, fichier)) {
        nb_lignes++;
    }

    rewind(fichier); // On revient au début du fichier

    // Allocation mémoire 
    Dataset dataset;
    strcpy(dataset.name, name);
    dataset.nb_colonnes = nb_colonnes;
    dataset.nb_lignes = nb_lignes; 
    dataset.x = malloc(nb_lignes * sizeof(double *));
    dataset.y = malloc(nb_lignes * sizeof(int));

    // Chargement des données 
    fgets(ligne, MAX_LIGNE, fichier);
    for(int i = 0; i < nb_lignes; i++) {
        fgets(ligne, MAX_LIGNE, fichier);
        dataset.x[i]= malloc(nb_colonnes * sizeof(double));

        strToken = strtok(ligne, ",");
        for(int j = 0; j < nb_colonnes; j++) {
            dataset.x[i][j] = atof(strToken);
            strToken = strtok(NULL, ",");
        }
        dataset.y[i] = strToken;
    }

    // Fermeture du fichier
    fclose(fichier);
    return dataset;
}