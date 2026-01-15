#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#include "src/interface/interface.h"
#include "src/data/dataset.h"
#include "src/perceptron/perceptron.h"
#include "src/perceptron/training.h"
#include "src/stats/stats.h"
#include "src/viz/plot.h"

static Dataset *dataset_actuel = NULL;
static Dataset_Split *dataset_split_actuel = NULL;
static Perceptron *modele_actuel = NULL;
static TrainingLog *log_actuel = NULL;
static int log_count = 0;
static int nb_epochs = 0;

void clean_tab() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void pause_console() {
    printf("\nAppuyez sur Entrée pour continuer...");
    clean_tab();
    getchar();
}

void liberer_memoire_dataset() {
    if (dataset_actuel) {
        free_dataset(dataset_actuel);
        free(dataset_actuel);
        dataset_actuel = NULL;
    }
    if (dataset_split_actuel) {
        free(dataset_split_actuel);
        dataset_split_actuel = NULL;
    }
}

void afficher_version() {
    printf("\n\tVERSION DU PROJET\n");
    printf("Projet Perceptron version 1.0\n");
    printf("ESIEA 3A - Challenges techniques 1\n");
    printf("Effectué par Goma Dorian et SOUMELONG EBEMBO Frank\n");
}

void afficher_aide() {
    printf("\n\tMANUEL D'UTILISATION\n");
    printf("1. Chargez un fichier CSV (Option 3)\n");
    printf("2. Visualisez les données (Options 5 et 6)\n");
    printf("3. Initialisez le Percepetron (Option 7)\n");
    printf("4. Entraînez le Perceptron (Option 8)\n");
    printf("5. Testez et Analysez (Option 10, 11, 12)\n");
}

void load_new_dataset() {
    liberer_memoire_dataset();

    char filename[256];
    char chemin[512];
    char nom[100];
    float ratio;

    printf("\nSaisir le nom du fichier (ex: iris.csv) : ");
    if (scanf("%127s", filename) != 1) return;
    clean_tab();

    snprintf(chemin, sizeof(chemin), "data/%s", filename);

    printf("\nNom du Dataset : ");
    if (fgets(nom, sizeof(nom), stdin)) {
        nom[strcspn(nom, "\n")] = '\0';
    }

    printf("\nImportation de %s...\n", chemin);

    dataset_actuel = malloc(sizeof(Dataset));
    if (dataset_actuel == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        return;
    }
    *dataset_actuel = load_csv(chemin, nom);

    if (dataset_actuel->nb_lignes == 0) {
        printf("Fichier non trouvé ou vide. Vérifiez le nom.\n");
        free(dataset_actuel);
        dataset_actuel = NULL;
        return;
    }

    do {
        printf("Saisir le ratio d'entraînement : ");

        if (scanf("%f", &ratio) != 1) {
            printf("Ce n'est pas un nombre valide.\n");
            clean_tab();
            ratio = -1;
            continue;
        }

        if (ratio <= 0.0 || ratio >= 1.0) {
            printf("Erreur : Le ratio doit être strictement entre 0 et 1.\n");
        }
    } while (ratio <= 0.0 || ratio >= 1.0);

    dataset_split_actuel = malloc(sizeof(Dataset_Split));
    *dataset_split_actuel = split_dataset(dataset_actuel, ratio);

    printf("\nDataset chargé.\n");
}

void afficher_datasets(const Dataset *d, const char *titre) {
    if (!d) return;

    if (titre) printf("\n %s \n", titre);

    if (d->feature_names) {
        printf("\nLes colonnes sont : ");
        for (int i = 0; i < d->nb_colonnes; i++) {
            printf("%s ", d->feature_names[i]);
        }
    }

    for (int i = 0; i < d->nb_lignes; i++) {
        printf("\nEchantillon %d : ", i + 1);
        for (int j = 0; j < d->nb_colonnes; j++) {
            printf("%.2f ", d->x[i][j]);
        }
        printf("-> %d", d->y[i]);
    }
    printf("\n");
}

void liste_datasets() {
    printf("\n\t\tFichiers disponibles\n");
    DIR *d;
    struct dirent *dir;
    d = opendir("data");

    if (d) {
        int fichier = 0;
        while ((dir = readdir(d)) != NULL) {
            if (strstr(dir->d_name, ".csv")) {
                printf(" -> %s\n", dir->d_name);
                fichier++;
            }
        }
        closedir(d);
        if (fichier == 0) printf("Aucun fichier .csv trouvé.\n");
    } else {
        printf("Erreur : Dossier 'data' introuvable.\n");
    }

    printf("\n\t\tDataset chargé en mémoire\n");
    if (dataset_actuel) {
        printf("Nom : %s\n", dataset_actuel->name);
        printf("Taille : %d lignes x %d colonnes\n", dataset_actuel->nb_lignes, dataset_actuel->nb_colonnes);
        printf("Nombre de classes : %d\n", dataset_actuel->nb_classes);
        afficher_datasets(dataset_actuel, "Dataset complet");
    } else {
        printf("Aucun dataset chargé.\n");
    }

    if (dataset_split_actuel) {
        printf("Entrainement : %d / Test : %d\n",
               dataset_split_actuel->entrainement.nb_lignes,
               dataset_split_actuel->test.nb_lignes);
        afficher_datasets(&dataset_split_actuel->entrainement, "Jeu entrainement");
        afficher_datasets(&dataset_split_actuel->test, "Jeu test");
    }
}

void mode_entrainement_visuel() {
    if (!dataset_actuel) {
        printf("Erreur: Aucun dataset chargé (Option 3).\n");
        return;
    }

    if (!modele_actuel) {
        printf("Erreur: Perceptron non initialisé.\n");
        printf("Veuillez d'abord initialiser le modèle (Option 7).\n");
        return;
    }
    
    int epochs;
    int f1 = 0, f2 = 1;

    printf("\n--- Mode Entraînement Visuel (GIF) ---\n");
    printf("Paramètres actuels du modèle : Learning Rate = %f\n", modele_actuel->lr);
    
    // 2. Choix des axes (seulement si plus de 2 colonnes)
    if (dataset_actuel->nb_colonnes > 2) {
        // Nettoyage buffer avant scanf pour éviter les sauts
        clean_tab(); 
        
        printf("Choix Axe X (0-%d) : ", dataset_actuel->nb_colonnes - 1);
        if (scanf("%d", &f1) != 1) return;
        
        printf("Choix Axe Y (0-%d) : ", dataset_actuel->nb_colonnes - 1);
        if (scanf("%d", &f2) != 1) return;
    }

    // 3. On demande juste la durée de l'animation
    printf("Nombre d'images (Epochs) à générer : ");
    if (scanf("%d", &epochs) != 1) return;

    printf("Génération des frames en cours... (Cela peut prendre du temps)\n");

    int dummy_log_size;
    for (int e = 0; e < epochs; e++) {
        printf("\rTraitement image %d/%d | ", e + 1, epochs);
        fflush(stdout); // Force l'affichage immédiat

        // 1. Entraînement sur 1 seule epoch avec le modèle existant
        TrainingLog *log = train_perceptron(modele_actuel, dataset_actuel, dataset_actuel, 1, &dummy_log_size);
        
        // On libère le log immédiatement car on ne le stocke pas pour l'historique ici
        free(log); 

        // 2. Génération de l'image pour cette étape
        plot_save_frame(dataset_actuel, modele_actuel, f1, f2, e);
    }
    
    printf("\nAssemblage du GIF...\n");
    generate_gif_from_frames();
}

void lancement_interface() {
    int choix;
    do {
        system("clear");
        printf("\n\t\tPERCEPTRON\n");
        printf("1. Version du programme\n");
        printf("2. Aide\n");
        printf("3. Charger un fichier CSV\n");
        printf("4. Liste des datasets & Info Mémoire\n");
        printf("5. Informations sur les colonnes (Stats)\n");
        printf("6. Visualiser 2 colonnes\n");
        printf("7. Initialisation du perceptron\n");
        printf("8. Entraînement\n");
        printf("9. Charger/Sauvegarder modèle\n");
        printf("10. Prédiction (Test)\n");
        printf("11. Historique performances\n");
        printf("12. Affichage Frontière de décision\n");
        printf("13. Entraînement visuel (GIF)\n");
        printf("14. Quitter\n"); 
        printf("\nVotre choix : ");

        if (scanf("%d", &choix) != 1) {
            clean_tab();
            continue;
        }
        clean_tab();

        switch (choix) {
            case 1:
                afficher_version();
                break;
            case 2:
                afficher_aide();
                break;
            case 3:
                load_new_dataset();
                break;
            case 4:
                liste_datasets();
                break;
            case 5:
                if (dataset_actuel) {
                    dataset_stats(dataset_actuel);
                } else {
                    printf("Veuillez charger un dataset d'abord.\n");
                }
                break;
            case 6:
                if (dataset_actuel) {
                    plot_interactive_scatter(dataset_actuel);
                } else {
                    printf("Veuillez charger un dataset d'abord.\n");
                }
                break;
            case 7:
                if (!dataset_actuel) {
                    printf("Dataset non chargé\n");
                } else {
                    if (modele_actuel) {
                        perceptron_free(modele_actuel);
                        modele_actuel = NULL;
                    }
                    double lr;
                    printf("Dataset: %d classes, %d colonnes\n", dataset_actuel->nb_classes, dataset_actuel->nb_colonnes);
                    printf("Taux d'Apprentissage : ");
                    scanf("%lf", &lr);
                    printf("Nombre d'epochs : ");
                    scanf("%d", &nb_epochs);
                    modele_actuel = perceptron_create(dataset_actuel->nb_colonnes, dataset_actuel->nb_classes, lr);
                    printf("Modele initalisé.\n");
                }
                break;
            case 8:
                if (!modele_actuel) {
                    printf("\nPerceptron non initialisé\n");
                } else if (!dataset_split_actuel) {
                    printf("\nLe dataset n'est pas divisé\n");
                } else {
                    printf("\nDemarrage sur %d epochs\n", nb_epochs);
                    if (log_actuel) free(log_actuel);
                    log_actuel = train_perceptron(modele_actuel, &dataset_split_actuel->entrainement,
                                                  &dataset_split_actuel->test, nb_epochs, &log_count);
                    printf("\nPrécision Train : %.2f%%\n", log_actuel[log_count - 1].train_accuracy * 100);
                    printf("Précision Test : %.2f%%\n", log_actuel[log_count - 1].test_accuracy * 100);
                }
                break;
            case 9:
                {
                    printf("\n1. Sauvegarder\n2. Charger\nChoix: ");
                    int sub;
                    scanf("%d", &sub);
                    char fName[256], path[512];
                    printf("Nom fichier : ");
                    scanf("%255s", fName);
                    snprintf(path, sizeof(path), "models/perceptron/%s.bin", fName);
                    
                    if (sub == 1 && modele_actuel) {
                        perceptron_save(modele_actuel, path);
                        printf("Sauvegardé.\n");
                    } else if (sub == 2) {
                        if (modele_actuel) perceptron_free(modele_actuel);
                        modele_actuel = perceptron_load(path);
                        if (modele_actuel) printf("Chargé.\n");
                    }
                }
                break;
            case 10:
                if(!modele_actuel || !dataset_split_actuel) {
                    printf("\nModèle ou données de test manquantes\n");
                } else {
                    printf("\n\t\tRésultst jeu de test\n");
                    int correct = 0;
                    int total = dataset_split_actuel->test.nb_lignes;
                    printf("Echantillon | Attendu | Prédit | Résultat\n");
                    for(int i = 0; i < total; i++) {
                        int prediction = perceptron_predict(modele_actuel, dataset_split_actuel->test.x[i]);
                        int attendu = dataset_split_actuel->test.y[i];
                        if(prediction == attendu) {
                            correct++;
                        }
                        printf(" %03d | %d | %d | %s\n", i, attendu, prediction, (prediction == attendu) ? "Ok" : "Non");
                    }
                double acc = (double)correct / total * 100;
                printf("\nPrécision totale : %.2lf%% (%d/%d corrects)\n", acc, correct, total);
                }
                break; 
            case 11:
                if (log_actuel) {
                    for (int i = 0; i < log_count; i++)
                        printf("Epoch %d: Train %.1f%% | Test %.1f%%\n",
                               log_actuel[i].epoch, log_actuel[i].train_accuracy * 100, log_actuel[i].test_accuracy * 100);
                }
                break;
            case 12:
                if (dataset_actuel && modele_actuel) plot_interactive_boundary(dataset_actuel, modele_actuel);
                break;
            case 13:
                mode_entrainement_visuel();
                break;
            case 14:
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide.\n");
        }
        if (choix != 13) pause_console();
    } while (choix != 13);
}