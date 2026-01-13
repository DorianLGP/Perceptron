#ifndef PERCEPTRON_H
#define PERCEPTRON_H
 
// Stockage des paramètres 
typedef struct{
    int n_entrées;   // Nombres d'entrées
    int n_classes;   // Nombres de classes
    double *poids;   // tableau des poids 
    double biais;    // Biais
    double lr;       // learning rate 
} Perceptron;
 
/* Initialisation / destruction */
Perceptron perceptron_create(int n_entrées, int n_classes, double lr);
void perceptron_free(Perceptron *p);
 
/* Prédiction */
int perceptron_predict(const Perceptron *p, const double *x);
 
/* Sauvegarde / chargement */
void perceptron_save(const Perceptron *p, const char *filepath);
Perceptron perceptron_load(const char *filepath);
 
#endif