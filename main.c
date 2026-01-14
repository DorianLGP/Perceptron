#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "dataset.h" // Le Makefile trouve ce fichier dans src/data/

// Fonction utilitaire pour afficher le contenu brut (utile pour déboguer)
void debug_print_content(const Dataset *d) {
    printf("--- Apercu du contenu (max 10 lignes) ---\n");
    int limit = (d->nb_lignes > 10) ? 10 : d->nb_lignes;
    
    for (int i = 0; i < limit; i++) {
        printf("Ligne %02d | X: [ ", i);
        for (int j = 0; j < d->nb_colonnes; j++) {
            printf("%.2f ", d->x[i][j]);
        }
        printf("] -> Y: %d\n", d->y[i]);
    }
    if (d->nb_lignes > limit) printf("... (%d autres lignes masquées)\n", d->nb_lignes - limit);
    printf("-----------------------------------------\n");
}

int main() {
    // 1. Initialisation aléatoire
    srand(time(NULL));

    // Chemin vers ton fichier (relatif à la racine où tu lances ./perceptron)
    const char *filepath = "data/csv_exemple.csv";

    printf("\n=== TEST MODULE DATA AVEC '%s' ===\n\n", filepath);

    // --- ÉTAPE 1 : Chargement ---
    printf("[1] Chargement du CSV...\n");
    // Note : Si le fichier n'existe pas, load_csv arrêtera le programme (exit)
    Dataset d = load_csv(filepath, "Dataset Exemple");
    
    // Affichage des métadonnées
    print_dataset(&d);
    
    // Affichage d'un aperçu des données chargées
    debug_print_content(&d);

    // --- ÉTAPE 2 : Split Train/Test ---
    printf("\n[2] Division Train/Test (Ratio 0.8)...\n");
    Dataset_Split split = split_dataset(&d, 0.8);

    printf(" -> Train : %d lignes\n", split.entrainement.nb_lignes);
    printf(" -> Test  : %d lignes\n", split.test.nb_lignes);

    // --- ÉTAPE 3 : Sauvegarde pour vérification ---
    printf("\n[3] Sauvegarde des resultats dans 'data/'...\n");
    save_dataset_csv(&split.entrainement, "data/debug_train.csv");
    save_dataset_csv(&split.test, "data/debug_test.csv");
    printf("✅ Fichiers 'debug_train.csv' et 'debug_test.csv' générés.\n");

    // --- ÉTAPE 4 : Nettoyage ---
    printf("\n[4] Libération de la mémoire...\n");
    free_dataset(&split.entrainement);
    free_dataset(&split.test);
    free_dataset(&d);

    printf("✅ Fin du test avec succès.\n");

    return 0;
}