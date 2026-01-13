#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <perceptron.h>
// Stockage des paramètres 
typedef struct{
    int n_entrées;   // Nombres d'entrées
    double *poids;   // tableau des poids 
    double biais;    // Biais
    double lr;       // learning rate 
} Perceptron;

// allouage et initialisation des poids
Perceptron *perceptron_create(int n_entrées,double learning_rate,int n_classes){
    Perceptron *p = malloc(sizeof(Perceptron));
    if (!p) return NULL;
    p->n_entrées=n_entrées;
    p->lr=learning_rate;
    p->n_classes=n_classes;
    p->biais = 0.0;
     
    p->poids = malloc(n_classes * sizeof(double *));
    p->biais = malloc(n_classes * sizeof(double));
    if (!p->poids){
        free(p);
        return NULL;
    }
// Initialisation simple des poids(petites valeurs aléatoires)
srand(unsigned int)time(NULL);
    for (int i = 0; i < n_classes; i++) {
        p->poids[i] = malloc(n_entrées * sizeof(double));
        for (int j = 0; j < n_entrées; j++)
            p->poids[i][j] = poids_aléatoire();
        p->bias[i] = poids_alétoire();
    }
    // Entre -0.5 et 0.5
    p->poids[i] = ((double)rand() /RAND_MAX) -0.5;

return p;
}

// Liberation de P
void perceptron_free(Perceptron *p){
    if(!p) return;
   for (int i = 0; i < p->n_classes; i++)
        free(p->poids[i]);
    free(p->poids);
    free(p->biais);
}

// Fonctions d'activation et de seuil 

// Somme pondérée
double perceptron_sum(constPerceptron *p, const double *entrées){
    double Z = p->biais;
    for(int i = 0; i < p->n_entrées;i++){
       Z += p->poids[i] * entrées[i];
     }
     return Z;
}
 
// Fonction d'activation(seuil)
int step_fonction(double Z){
    return (Z >= 0.0) ? 1 : 0;
}

// Prediction complete 
int perceptron_predict(const Perceptron *p,const double *entrées){
    double Z = perceptron_sum(p, entrées);
    return step_fonction(Z);
}
 // Entrainement du proceptron pour le dataset

// Mise à jour des poids pour entrainement 
void perceptron_update(Perceptron *p, const double *entrées, int target) {
    int y_pred = perceptron_predict(p, entrées);
    int error = target - y_pred; // peut être -1, 0 ou 1

    // Mise à jour des poids
    for (int i = 0; i < p->n_entrées; i++) {
        p->poids[i] += p->lr * error * entrées[i];
    }
    // Mise à jour du biais
    p->bias += p->lr * error;
}

// Entrainement sur plusieurs époques 
void perceptron_train(Perceptron *p,
                      const double *X, // taille: n_samples * n_entrées
                      const int *y,    // taille: n_samples
                      int n_samples,
                      int n_epochs) {
    for (int epoch = 0; epoch < n_epochs; epoch++) {
        int total_errors = 0;

        for (int i = 0; i < n_samples; i++) {
            const double *x_i = &X[i * p->n_entrées];
            int target = y[i];

            int y_pred = perceptron_predict(p, x_i);
            int error = target - y_pred;

            if (error != 0) {
                total_errors++;
                // mise à jour
                for (int j = 0; j < p->n_entrées; j++) {
                    p->poids[j] += p->lr * error * x_i[j];
                }
                p->biais += p->lr * error;
            }
        }

        printf("Epoch %d, erreurs: %d\n", epoch, total_errors);
        if (total_errors == 0) {
            // convergence
            break;
        }
    }
}
 // Chargement et souvegarde du modele 
 void perceptron_save(const Perceptron *p, const char *filepath) {
    FILE *f = fopen(filepath, "wb");
    if (!f) {
        perror("Erreur sauvegarde perceptron");
        return;
    }

    fwrite(&p->n_entrées, sizeof(int), 1, f);
    fwrite(&p->n_classes, sizeof(int), 1, f);
    fwrite(&p->learning_rate, sizeof(double), 1, f);

    for (int c = 0; c < p->n_classes; c++) {
        fwrite(p->poids[c], sizeof(double), p->n_features, f);
        fwrite(&p->biais[c], sizeof(double), 1, f);
    }

    fclose(f);
}//teste

 