#include <stdio.h>
#include <stdlib.h>
#include <
time.h>
// Stockage des paramètres 
typedef struct{
    int n_entrées;   // Nombres d'entrées
    double *poids;   // tableau des poids 
    double biais;    // Biais
    double lr;       // learning rate 
} Perceptron;

// allouage et initialisation des poids
Perceptron *perceptron_create(int n_entrées,double learning_rate){
    Perceptron *p = malloc(sizeof(Perceptron));
    if (!p) return NULL;
    p->n_entrées=n_entrées;
    p->lr=learning_rate;
    p->biais = 0.0;
     
    p->poids = malloc(n_entrées * sizeof(double));
    if (!p->poids){
        free(p);
        return NULL;
    }
// Initialisation simple des poids(petites valeurs aléatoires)
srand(unsigned int)time(NULL);
for (int i = 0; i < n_entrées; i++){
    // Entre -0.5 et 0.5
    p->poids[i] = ((double)rand() /RAND_MAX) -0.5;
}
return p;
}

// Liberation de P
void perceptron_free(Perceptron *p){
    if(!p) return;
    free(p->poids);
    free(p);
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
 
// Fonctin d'activation(seui)
int step_fonction(double Z){
    return (Z >= 0.0) ? 1 : 0;
}

// Prediction complete 
int perceptron_predict(const Perceptron *p,const double *entrées){
    double Z = perceptron_sum(p, entrées);
    return step_fonction(Z);
}
