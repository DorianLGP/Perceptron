#ifndef TRAINING_H
#define TRAINING_H

#include "../data/dataset.h" 
#include "perceptron.h"

typedef struct {
    int epoch;
    double train_accuracy;
    double test_accuracy;
} TrainingLog;

/* Entraînement + journalisation */
TrainingLog *train_perceptron(Perceptron *p, const Dataset *entrainement, const Dataset *test, int epochs, int *log_size);

/* Sauvegarde des logs (Prototype corrigé pour correspondre au .c) */
void save_training_log(const TrainingLog *logs, int log_size, const char *filepath);

#endif