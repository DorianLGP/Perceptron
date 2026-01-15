#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include "stats.h"

double moyenne(double *valeurs, int n) {
    double somme = 0.0;
    for (int i = 0; i < n; i++) somme += valeurs[i];
    return somme / n;
}

double mediane(double *valeurs, int n) {
    // Copie du tableau pour ne pas modifier l'original
    double *tmp = malloc(n * sizeof(double));
    if (!tmp) return 0.0; // Sécurité allocation

    for (int i = 0; i < n; i++) tmp[i] = valeurs[i];

    // Tri à bulles (Bubble Sort)
    // AJOUT DES ACCOLADES ICI POUR CORRIGER LE WARNING
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (tmp[i] > tmp[j]) {
                double t = tmp[i];
                tmp[i] = tmp[j];
                tmp[j] = t;
            }
        }
    }

    // Calcul de la médiane (bien en dehors de la boucle)
    double m = (n % 2 == 0) ?
               (tmp[n/2 - 1] + tmp[n/2]) / 2.0 :
               tmp[n/2];

    free(tmp);
    return m;
}

double ecart_type(double *valeurs, int n) {
    double m = moyenne(valeurs, n);
    double s = 0.0;
    for (int i = 0; i < n; i++)
        s += (valeurs[i] - m) * (valeurs[i] - m);
    return sqrt(s / n);
}

void dataset_stats(const Dataset *dataset) {
    for (int j = 0; j < dataset->nb_colonnes; j++) {
        double *col = malloc(dataset->nb_lignes * sizeof(double));
        if (!col) continue;

        for (int i = 0; i < dataset->nb_lignes; i++)
            col[i] = dataset->x[i][j];

        printf("Colonne %d : moyenne = %.3f, mediane = %.3f, ecart_type = %.3f\n", 
               j, 
               moyenne(col, dataset->nb_lignes), 
               mediane(col, dataset->nb_lignes), 
               ecart_type(col, dataset->nb_lignes));
        
        free(col);
    }
}