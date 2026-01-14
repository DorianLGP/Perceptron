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
/* CORRECTION ICI : Changement de "entrainement_perceptron" en "train_perceptron" */
TrainingLog *train_perceptron(Perceptron *p, const Dataset *entrainement, const Dataset *test, int epochs, int *log_size);

/* Fonction optionnelle pour sauvegarder les logs (si tu l'as ajoutée) */
void save_training_logs(const char *filepath, TrainingLog *logs, int count);

#endif