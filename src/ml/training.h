#ifndef TRAINING_H
#define TRAINING_H

#include "dataset.h"
#include "perceptron.h"

typedef struct {
    int epoch;
    double train_accuracy;
    double test_accuracy;
} TrainingLog;

/* Entraînement + journalisation */
TrainingLog *entrainement_perceptron(Perceptron *p, const Dataset *entrainement, const Dataset *test, int epochs, int *log_size);

#endif
