#include <stdlib.h>
#include "training.h"


static double compute_accuracy(const Perceptron *p,
                               const Dataset *dataset) {
    int correct = 0;

    for (int i = 0; i < dataset->nb_lignes; i++) {
        int pred = perceptron_predict(p, dataset->x[i]);
        if (pred == dataset->y[i])
            correct++;
    }

    return (double)correct / dataset->nb_lignes;
}

TrainingLog *train_perceptron(Perceptron *p, const Dataset *train, const Dataset *test, int epochs, int *log_size , double lr) {
    TrainingLog *logs = malloc(epochs * sizeof(TrainingLog));
    if (!logs) return NULL;

    for (int e = 0; e < epochs; e++) {
        perceptron_train(p,
                          train->x,
                          train->y,
                          train->nb_lignes,
                          lr);

        logs[e].epoch = e + 1;
        logs[e].train_accuracy = compute_accuracy(p, train);
        logs[e].test_accuracy  = compute_accuracy(p, test);

        printf("Epoch %d | Train acc: %.2f | Test acc: %.2f\n",
               logs[e].epoch,
               logs[e].train_accuracy,
               logs[e].test_accuracy);

    }

    *log_size = epochs;
    return logs;
}
