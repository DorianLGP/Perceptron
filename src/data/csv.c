#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dataset.h"

#define MAX_LIGNE 100
#define MAX_LABELS 10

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
    char labels_connus[MAX_LABELS][50]; // Stocke les noms de labels trouvés
    int nb_labels_trouves = 0;

    fgets(ligne, MAX_LIGNE, fichier); 

    for(int i = 0; i < nb_lignes; i++) {
        if(fgets(ligne, MAX_LIGNE, fichier)) {
            // Nettoyage de la ligne (enlève le \n à la fin)
            ligne[strcspn(ligne, "\r\n")] = 0;

            dataset.x[i] = malloc(nb_colonnes * sizeof(double));
            char *strToken = strtok(ligne, ",");

            // Lecture des colonnes
            for(int j = 0; j < nb_colonnes; j++) {
                if(strToken) {
                    dataset.x[i][j] = atof(strToken);
                    strToken = strtok(NULL, ",");
                }
            }

            // Gestion du Label
            if(strToken) {
                int id_trouve = -1;
                // On cherche si on a déjà vu ce nom de label
                for(int k = 0; k < nb_labels_trouves; k++) {
                    if(strcmp(labels_connus[k], strToken) == 0) {
                        id_trouve = k;
                        break;
                    }
                }

                // Si c'est un nouveau label, on l'ajoute au dictionnaire
                if(id_trouve == -1 && nb_labels_trouves < MAX_LABELS) {
                    strcpy(labels_connus[nb_labels_trouves], strToken);
                    id_trouve = nb_labels_trouves;
                    nb_labels_trouves++;
                    printf("Nouveau label detecte : %s -> ID : %d\n", strToken, id_trouve);
                }
                
                dataset.y[i] = id_trouve; // On stocke l'ID (0, 1, 2...)
            }
        }
    }

    fclose(fichier);
    return dataset;
}