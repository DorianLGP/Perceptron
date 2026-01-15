#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "perceptron.h"

/* -------------------------------------------------------------------------
   Creation d’un perceptron multi-classes (One-vs-Rest)
   ------------------------------------------------------------------------- */
Perceptron *perceptron_create(int nb_colonnes, int nb_classes, double lr) {
    // Allocation de la structure principale
    Perceptron *p = malloc(sizeof(Perceptron));
    if (!p) {
        fprintf(stderr, "Erreur: malloc Perceptron\n");
        return NULL;
    }

    p->nb_colonnes = nb_colonnes;
    p->nb_classes  = nb_classes;
    p->lr          = lr;

    // Allocation des tableaux de poids et de biais
    p->weights = malloc(nb_classes * sizeof(double *));
    p->biais   = malloc(nb_classes * sizeof(double));
    if (!p->weights || !p->biais) {
        fprintf(stderr, "Erreur: malloc weights/biais\n");
        free(p->weights);
        free(p->biais);
        free(p);
        return NULL;
    }

    // Initialisation des poids et biais pour chaque classe
    for (int c = 0; c < nb_classes; c++) {
        p->weights[c] = malloc(nb_colonnes * sizeof(double));
        if (!p->weights[c]) {
            fprintf(stderr, "Erreur: malloc weights[%d]\n", c);
            // Libération partielle en cas d’erreur
            for (int k = 0; k < c; k++) {
                free(p->weights[k]);
            }
            free(p->weights);
            free(p->biais);
            free(p);
            return NULL;
        }

        // Biais initialisé à 0
        p->biais[c] = 0.0;

        // Initialisation aléatoire des poids avec petites valeurs
        double scale = 1.0 / sqrt(nb_colonnes);
        for (int j = 0; j < nb_colonnes; j++) {
            double r = (double)rand() / RAND_MAX;   // dans [0,1]
            p->weights[c][j] = r * 2 * scale - scale; // dans [-scale, +scale]
        }
    }

    return p;
}

/* -------------------------------------------------------------------------
   Libération mémoire du perceptron
   ------------------------------------------------------------------------- */
void perceptron_free(Perceptron *p) {
    if (!p) return;

    // Libération des poids de chaque classe
    for (int c = 0; c < p->nb_classes; c++) {
        free(p->weights[c]);
    }

    // Libération des tableaux principaux
    free(p->weights);
    free(p->biais);

    // Libération de la structure
    free(p);
}

/* -------------------------------------------------------------------------
   Calcul du score d’une classe :
   score = w · x + biais 
   ------------------------------------------------------------------------- */
static inline double perceptron_score(const Perceptron *p, const double *x, int class_id) {
    const double *w = p->weights[class_id];
    double z = p->biais[class_id];

    for (int i = 0; i < p->nb_colonnes; i++) {
        z += w[i] * x[i];
    }

    return z;
}

/* -------------------------------------------------------------------------
   Prédiction multi-classes :
   ------------------------------------------------------------------------- */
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

/* -------------------------------------------------------------------------
   Entraînement du perceptron (One-vs-Rest)
   ------------------------------------------------------------------------- */
void perceptron_entrainement(Perceptron *p, double **X, int *y, int nb_lignes, int n_epochs) {
    for (int epoch = 0; epoch < n_epochs; epoch++) {
        int errors = 0;

        for (int i = 0; i < nb_lignes; i++) {
            int y_pred = perceptron_predict(p, X[i]);
            int y_true = y[i];

            if (y_pred != y_true) {
                errors++;

                // Renforcer la classe correcte
                for (int j = 0; j < p->nb_colonnes; j++) {
                    p->weights[y_true][j] += p->lr * X[i][j];
                }
                p->biais[y_true] += p->lr;

                // Pénaliser la classe prédite à tort
                for (int j = 0; j < p->nb_colonnes; j++) {
                    p->weights[y_pred][j] -= p->lr * X[i][j];
                }
                p->biais[y_pred] -= p->lr;
            }
        }

        // Décommenter pour suivre l’apprentissage
        // printf("Epoch %d | erreurs = %d\n", epoch + 1, errors);

        // Arrêt anticipé si plus aucune erreur
        if (errors == 0) break;
    }
}

/* -------------------------------------------------------------------------
   Sauvegarde du perceptron 
   ------------------------------------------------------------------------- */
void perceptron_save(const Perceptron *p, const char *filepath) {
    FILE *f = fopen(filepath, "wb");
    if (!f) {
        perror("Erreur ouverture fichier sauvegarde");
        return;
    }

    if (fwrite(&p->nb_colonnes, sizeof(int), 1, f) != 1 ||
        fwrite(&p->nb_classes,  sizeof(int), 1, f) != 1 ||
        fwrite(&p->lr,          sizeof(double), 1, f) != 1) {
        fprintf(stderr, "Erreur écriture header perceptron\n");
        fclose(f);
        return;
    }

    for (int c = 0; c < p->nb_classes; c++) {
        if (fwrite(p->weights[c], sizeof(double), p->nb_colonnes, f) != (size_t)p->nb_colonnes ||
            fwrite(&p->biais[c],   sizeof(double), 1, f) != 1) {
            fprintf(stderr, "Erreur écriture poids/biais classe %d\n", c);
            fclose(f);
            return;
        }
    }

    fclose(f);
}

/* -------------------------------------------------------------------------
   Chargement d’un perceptron depuis un fichier binaire
   ------------------------------------------------------------------------- */
Perceptron *perceptron_load(const char *filepath) {
    FILE *f = fopen(filepath, "rb");
    if (!f) {
        perror("Erreur ouverture fichier chargement");
        return NULL;
    }

    int nb_col, nb_cl;
    double lr;

    if (fread(&nb_col, sizeof(int), 1, f) != 1 ||
        fread(&nb_cl,  sizeof(int), 1, f) != 1 ||
        fread(&lr,     sizeof(double), 1, f) != 1) {
        fprintf(stderr, "Erreur lecture header perceptron\n");
        fclose(f);
        return NULL;
    }

    Perceptron *p = perceptron_create(nb_col, nb_cl, lr);
    if (!p) {
        fprintf(stderr, "Erreur création perceptron lors du chargement\n");
        fclose(f);
        return NULL;
    }

    for (int c = 0; c < p->nb_classes; c++) {
        if (fread(p->weights[c], sizeof(double), p->nb_colonnes, f) != (size_t)p->nb_colonnes ||
            fread(&p->biais[c],   sizeof(double), 1, f) != 1) {
            fprintf(stderr, "Erreur lecture poids/biais classe %d\n", c);
            fclose(f);
            perceptron_free(p);
            return NULL;
        }
    }

    fclose(f);
    return p;
}

/* -------------------------------------------------------------------------
    Affichage des poids et biais du perceptron
   ------------------------------------------------------------------------- */
void perceptron_print(const Perceptron *p) {
    printf("Perceptron : %d features, %d classes, lr = %f\n",
           p->nb_colonnes, p->nb_classes, p->lr);

    for (int c = 0; c < p->nb_classes; c++) {
        printf("Classe %d : biais = %.6f\n", c, p->biais[c]);
        for (int j = 0; j < p->nb_colonnes; j++) {
            printf("  w[%d] = %.6f\n", j, p->weights[c][j]);
        }
    }
}