#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "src/data/dataset.h"
#include "src/data/csv.h"

int main() {
    const char *filepath = "data/csv_exemple.csv";
    const char *dataset_name = "Iris Mini Dataset";

    printf("--- Chargement du fichier CSV ---\n");
    Dataset ds = load_csv(filepath, dataset_name);

    printf("\n--- Affichage du Dataset Complet ---\n");
    print_dataset(&ds);

    printf("\n\n--- Test du Split (80%% Train, 20%% Test) ---\n");
    Dataset_Split split = split_dataset(&ds, 0.8);

    printf("Taille Entrainement : %d lignes\n", split.entrainement.nb_lignes);
    printf("Taille Test         : %d lignes\n", split.test.nb_lignes);

    // Nettoyage de la mémoire
    // Note : Pense à libérer aussi les datasets du split si nécessaire
    free_dataset(&ds);

    printf("\nTest terminé avec succès.\n");

    return 0;
}