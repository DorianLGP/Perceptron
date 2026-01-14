#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "src/data/dataset.h"
#include "src/data/csv.h"

int main() {
    const char *filepath = "data/csv_exemple.csv";
    const char *dataset_name = "Iris Mini Dataset";
    int epochs;
    double learning_rate;

    printf("--- Chargement du fichier CSV ---\n");
    Dataset ds = load_csv(filepath, dataset_name);

    printf("\n--- Affichage du Dataset Complet ---\n");
    print_dataset(&ds);

    printf("\n\n--- Test du Split (80%% Train, 20%% Test) ---\n");
    Dataset_Split split = split_dataset(&ds, 0.8);

    printf("Taille Entrainement : %d lignes\n", split.entrainement.nb_lignes);
    printf("Taille Test         : %d lignes\n", split.test.nb_lignes);
 
    printf("Entrez le nombre d'epochs : ");
    scanf("%d", &epochs);

    printf("Entrez le learning rate (ex: 0.1) : ");
    scanf("%lf", &lr);

    int log_size;
    TrainingLog *logs = train_perceptron(&p, &train, &test, epochs, lr, &log_size);

    // Affichage final
    printf("\n=== Resultats finaux ===\n");
    printf("Train accuracy: %.2f\n", logs[log_size - 1].train_accuracy);
    printf("Test accuracy : %.2f\n", logs[log_size - 1].test_accuracy);

    free(logs);

    // Nettoyage de la mémoire
    // Note : Pense à libérer aussi les datasets du split si nécessaire
    free_dataset(&ds);

    return 0;
}