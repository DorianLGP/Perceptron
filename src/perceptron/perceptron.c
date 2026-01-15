#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "perceptron.h"

/* Création du perceptron */
Perceptron *perceptron_create(int nb_colonnes, int nb_classes, double lr) {
    Perceptron *p = malloc(sizeof(Perceptron));
    if (!p) return NULL;

    p->nb_colonnes = nb_colonnes;
    p->nb_classes = nb_classes;
    p->lr = lr;

    p->weights = malloc(nb_classes * sizeof(double *));
    p->biais = malloc(nb_classes * sizeof(double));

    if (!p->weights || !p->biais) {
        free(p);
        return NULL;
    }

    for (int c = 0; c < nb_classes; c++) {
        p->weights[c] = malloc(nb_colonnes * sizeof(double));
        p->biais[c] = 0.0;

        for (int j = 0; j < nb_colonnes; j++) {
            // Initialisation aléatoire petite
        double scale = 1.0 / sqrt(nb_colonnes);
p->weights[c][j] = ((double)rand() / RAND_MAX) * 2*scale - scale;
        }
    }

    return p;
}

/* Libération mémoire */
void perceptron_free(Perceptron *p) {
    if (!p) return;

    for (int c = 0; c < nb_classes; c++) {
    p->weights[c] = malloc(nb_colonnes * sizeof(double));
    if (!p->weights[c]) {
        for (int k = 0; k < c; k++) free(p->weights[k]);
        free(p->weights);
        free(p->biais);
        free(p);
        return NULL;
    }
  }
}

/* Score pour une classe (Produit scalaire + biais) */
static inline double perceptron_score(const Perceptron *p, const double *x, int class_id) {
    const double *w = p->weights[class_id];
    double z = p->biais[class_id];

    for (int i = 0; i < p->nb_colonnes; i++)
        z += w[i] * x[i];
    return z;
}

/* Prédiction multi-classes (Argmax) */
int perceptron_predict(const Perceptron *p, const double *x) {
    int best_class = 0;
    double best_score = perceptron_score(p, x, 0);

    for (int c = 1; c < p->nb_classes; c++) {
        double score = perceptron_score(p, x, c);
        if (score > best_score) {
            best_score = score;
            best_class = c;
        }
    }
    return best_class;
}

/* Entraînement One-vs-Rest */
void perceptron_entrainement(Perceptron *p, double **X, int *y, int nb_lignes, int n_epochs) {
    for (int epoch = 0; epoch < n_epochs; epoch++) {
        int errors = 0;

        for (int i = 0; i < nb_lignes; i++) {
            int y_pred = perceptron_predict(p, X[i]);
            int y_true = y[i];

            if (y_pred != y_true) {
                errors++;

                // 1. Renforcer la classe VRAIE (y_true)
                // w = w + lr * x
                for (int j = 0; j < p->nb_colonnes; j++) {
                    p->weights[y_true][j] += p->lr * X[i][j];
                }
                p->biais[y_true] += p->lr;

                // 2. Pénaliser la classe FAUSSE (y_pred)
                // w = w - lr * x
                for (int j = 0; j < p->nb_colonnes; j++) {
                    p->weights[y_pred][j] -= p->lr * X[i][j];
                }
                p->biais[y_pred] -= p->lr;
            }
        }

        // printf("Epoch %d | erreurs = %d\n", epoch + 1, errors);

        if (errors == 0) break; // Arrêt anticipé si convergence
    }
}

/* Chargement / Sauvegardes inchangées mais inclus pour compilation complète */
void perceptron_save(const Perceptron *p, const char *filepath) {
    FILE *f = fopen(filepath, "wb");
    if (!f) { perror("Erreur sauvegarde"); return; }
    fwrite(&p->nb_colonnes, sizeof(int), 1, f);
    fwrite(&p->nb_classes, sizeof(int), 1, f);
    fwrite(&p->lr, sizeof(double), 1, f);
    for (int c = 0; c < p->nb_classes; c++) {
        fwrite(p->weights[c], sizeof(double), p->nb_colonnes, f);
        fwrite(&p->biais[c], sizeof(double), 1, f);
    }
    fclose(f);
}

Perceptron *perceptron_load(const char *filepath) {
    FILE *f = fopen(filepath, "rb");
    if (!f) { perror("Erreur chargement"); return NULL; }

    int nb_col, nb_cl;
    double lr;
    fread(&nb_col, sizeof(int), 1, f);
    fread(&nb_cl, sizeof(int), 1, f);
    fread(&lr, sizeof(double), 1, f);

    Perceptron *p = perceptron_create(nb_col, nb_cl, lr);
    for (int c = 0; c < p->nb_classes; c++) {
        fread(p->weights[c], sizeof(double), p->nb_colonnes, f);
        fread(&p->biais[c], sizeof(double), 1, f);
    }
    fclose(f);
    return p;
}
 