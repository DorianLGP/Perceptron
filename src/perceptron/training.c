#include <stdio.h>
#include <stdlib.h>
#include "training.h"

static double compute_accuracy(const Perceptron *p, const Dataset *dataset) {
    int correct = 0;
    for (int i = 0; i < dataset->nb_lignes; i++) {
        int pred = perceptron_predict(p, dataset->x[i]);
        if (pred == dataset->y[i])
            correct++;
    }
    return (double)correct / dataset->nb_lignes;
}

TrainingLog *train_perceptron(Perceptron *p, const Dataset *train, const Dataset *test, int epochs, int *log_size) {
    TrainingLog *logs = malloc(epochs * sizeof(TrainingLog));
    if (!logs) return NULL;

    for (int e = 0; e < epochs; e++) {
       
        perceptron_entrainement(p, train->x, train->y, train->nb_lignes, 1);

        logs[e].epoch = e + 1;
        logs[e].train_accuracy = compute_accuracy(p, train);
        logs[e].test_accuracy  = compute_accuracy(p, test);

        printf("Epoch %d/%d | Train acc: %.2f%% | Test acc: %.2f%%\n",
               logs[e].epoch, epochs,
               logs[e].train_accuracy * 100,
               logs[e].test_accuracy * 100);
    }

    *log_size = epochs;
    return logs;
}

// Sauvegarde des resultats pour replay 
void save_training_log(const TrainingLog *logs, int log_size, const char *filepath) {
    FILE *f = fopen(filepath, "w");
    if (!f) return;
        fprintf(f, "Epoch,Train_Acc,Test_Acc\n");
    for (int i = 0; i < log_size; i++) {
        fprintf(f, "%d,%.4f,%.4f\n", logs[i].epoch, logs[i].train_accuracy, logs[i].test_accuracy);
    }
    fclose(f);
    printf("Logs d'entrainement sauvegardes dans %s\n", filepath);
}
 