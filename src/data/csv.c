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
        Dataset vide = {0};
        return vide;
    }

    char ligne[MAX_LIGNE];
    char header_copy[MAX_LIGNE]; 

    int nb_lignes = 0;
    int nb_colonnes = 0;

    // Lecture de l'en-tête
    if(fgets(ligne, MAX_LIGNE, fichier)) {
        // Copie de la ligne pour extraire les noms 
        strcpy(header_copy, ligne);
        header_copy[strcspn(header_copy, "\r\n")] = 0; // Nettoyage du \n

        char *ptr = strtok(ligne, ",");
        while(ptr) {
            nb_colonnes++;
            ptr = strtok(NULL, ",");
        }
        nb_colonnes--; // On retire la colonne Label
    }

    // Compter les lignes de données
    while(fgets(ligne, MAX_LIGNE, fichier)) {
        nb_lignes++;
    }

    rewind(fichier); // On revient au début 

    // 2. Allocation
    Dataset dataset;
    strcpy(dataset.name, name);
    dataset.nb_colonnes = nb_colonnes;
    dataset.nb_lignes = nb_lignes; 
    dataset.x = malloc(nb_lignes * sizeof(double *));
    dataset.y = malloc(nb_lignes * sizeof(int));
    
    // Allocation du tableau de noms
    dataset.feature_names = malloc(nb_colonnes * sizeof(char*));

    // Récupération des noms de colonnes
    char *token_name = strtok(header_copy, ",");
    for(int j = 0; j < nb_colonnes; j++) {
        if(token_name) {
            // On alloue exactement la taille nécessaire 
            dataset.feature_names[j] = malloc(strlen(token_name) + 1);
            strcpy(dataset.feature_names[j], token_name);
            
            token_name = strtok(NULL, ",");
        } else {
            // Sécurité si le nom est vide
            dataset.feature_names[j] = malloc(8); // Taille de "Inconnu" + 1
            strcpy(dataset.feature_names[j], "Inconnu");
        }
    }

    // Chargement des données
    char labels_connus[MAX_LABELS][50]; 
    int nb_labels_trouves = 0;

    fgets(ligne, MAX_LIGNE, fichier); // On saute l'en-tête

    for(int i = 0; i < nb_lignes; i++) {
        if(fgets(ligne, MAX_LIGNE, fichier)) {
            ligne[strcspn(ligne, "\r\n")] = 0;

            dataset.x[i] = malloc(nb_colonnes * sizeof(double));
            char *strToken = strtok(ligne, ",");

            // Colonnes X
            for(int j = 0; j < nb_colonnes; j++) {
                if(strToken) {
                    dataset.x[i][j] = atof(strToken);
                    strToken = strtok(NULL, ",");
                }
            }

            // Label Y
            if(strToken) {
                int id_trouve = -1;
                for(int k = 0; k < nb_labels_trouves; k++) {
                    if(strcmp(labels_connus[k], strToken) == 0) {
                        id_trouve = k;
                        break;
                    }
                }

                if(id_trouve == -1 && nb_labels_trouves < MAX_LABELS) {
                    strcpy(labels_connus[nb_labels_trouves], strToken);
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