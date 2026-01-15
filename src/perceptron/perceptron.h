#ifndef PERCEPTRON_H
#define PERCEPTRON_H

typedef struct {
    int nb_colonnes;     // Nombre de colonnes
    int nb_classes;      // Nombre de classes
    double **weights;   // Poids
    double *biais;       // Biais 
    double lr;          // Learning rate
} Perceptron;

/* Initialisation / destruction */
Perceptron *perceptron_create(int nb_colonnes, int nb_classes, double lr);
void perceptron_free(Perceptron *p);

/* Prédiction */
int perceptron_predict(const Perceptron *p, const double *x);

/* Entraînement */
void perceptron_entrainement(Perceptron *p, double **X, int *y, int nb_lignes, int n_epochs);

/* Sauvegarde / chargement */
void perceptron_save(const Perceptron *p, const char *filepath);
Perceptron *perceptron_load(const char *filepath);

/* Affichage des poids et biais du perceptron*/
void perceptron_print(const Perceptron *p);
#endif
