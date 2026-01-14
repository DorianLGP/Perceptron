#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "dataset.h"
#include "perceptron.h"
#include "training.h"
#include "plot.h"

int main() {
    // 1. Initialisation aléatoire
    srand(time(NULL));
    const char *csv_path = "data/iris_lv2.csv";

    printf("\n=== TEST VISUALISATION FINALE (GROS POINTS + LIGNE) ===\n");

    // --- ÉTAPE 1 : CHARGEMENT ---
    printf("[1] Chargement des données...\n");
    Dataset d = load_csv(csv_path, "Dataset Viz");
    
    // Petite sécurité : on vérifie qu'il y a des données
    if (d.nb_lignes == 0) {
        printf("Erreur : Le dataset est vide ou non trouvé.\n");
        return 1;
    }

    // --- ÉTAPE 2 : ENTRAÎNEMENT (Obligatoire pour avoir une belle droite) ---
    printf("\n[2] Entraînement du modèle (pour placer la droite)...\n");
    
    // Création du perceptron
    Perceptron *p = perceptron_create(d.nb_colonnes, d.nb_classes, 0.01);
    
    // Entraînement rapide sur 1000 époques pour être sûr d'avoir une séparation nette
    int log_size;
    TrainingLog *logs = train_perceptron(p, &d, &d, 1000, &log_size);
    
    printf("    -> Précision finale : %.2f%%\n", logs[log_size-1].train_accuracy * 100);
    free(logs);

    // --- ÉTAPE 3 : VISUALISATION ---
    printf("\n[3] Lancement du graphique...\n");
    printf("    Choisissez deux axes où la séparation est visible.\n");
    printf("    Recommandation : X = 0 (Sepal Length) et Y = 2 (Petal Length)\n");
    
    // C'est cette fonction qui va utiliser ton nouveau code plot.c
    plot_interactive_boundary(&d, p);

    // --- ÉTAPE 4 : NETTOYAGE ---
    printf("\n[4] Nettoyage de la mémoire...\n");
    perceptron_free(p);
    free_dataset(&d);

    printf("Terminé.\n");
    return 0;
}