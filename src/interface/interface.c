#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#include "../data/dataset.h"
#include "../perceptron/perceptron.h"
#include "../perceptron/training.h"
#include "../stats/stats.h"
#include "../viz/plot.h"


/*On crée des variables statiques afin de faire continuer à tourner le code */
static Dataset *dataset_actuel = NULL;
static Dataset_Split *dataset_split_actuel = NULL;

static Perceptron *modele_actuel = NULL;
static TrainingLog *log_actuel = NULL;
static int log_count = 0; 
static int nb_epochs = 0;


void clean_tab() { //Lorsque le buffer n'est pas coorect
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

void pause_console() { // Entre chaque fonction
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

void afficher_aide(){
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
    scanf("%127s", filename); 
    clean_tab();

    sprintf(chemin,"data/%s", filename); //Ajoute data/nom du fichier au code

    printf("\nNom du Dataset : ");
    fgets(nom, 100, stdin);
    nom[strcspn(nom, "\n")] = '\0'; //Enleve le \n

    printf("\nImportation de %s...\n", chemin);

    dataset_actuel = malloc(sizeof(Dataset));
    if (dataset_actuel == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        return;
    }
    *dataset_actuel = load_csv(chemin, nom); 

    if(dataset_actuel->nb_lignes == 0) {
        printf("Fichier non trouvé ou vide. Vérifiez le nom.\n");
        free(dataset_actuel);
        dataset_actuel = NULL;
        return;
    }

    do {
        printf("Saisir le ratio d'entraînement : ");

        if(scanf("%f", &ratio) != 1) {
            printf("Ce n'est pas un nombre valide.\n");
            clean_tab();
            ratio = -1;
            continue;
        }

        if(ratio <= 0.0 || ratio >= 1.0) {
            printf("Erreur : Le ratio doit être strictement entre 0 et 1.\n");
        }
    } while(ratio <= 0.0 || ratio >= 1.0); //Si le ratio n'est pas compris entre 0 et 1 ressaisir une nouvelle valeur

    dataset_split_actuel = malloc(sizeof(Dataset_Split));
    *dataset_split_actuel = split_dataset(dataset_actuel, ratio);
    
    printf("\nDataset chargé.\n");
}

void afficher_datasets(const Dataset *d, const char *titre) {
    if(!d) {
        return;
    }

    // Affichage du titre pour utiliser le paramètre
    if(titre) {
        printf("\n %s \n", titre);
    }

    if(d->feature_names) {
        printf("\nLes colonnes sont : ");
        for(int i = 0; i < d->nb_colonnes; i++) {
            printf("%s ", d->feature_names[i]);
        }
    }

    for(int i = 0; i < d->nb_lignes; i++) {
        printf("\nEchantillon %d : ",i + 1);
        for(int j = 0; j < d->nb_colonnes; j++) {
            printf("%.2f ",d->x[i][j]);
        }
        printf("-> %d", d->y[i]);
    }
    printf("\n");
}

void liste_datasets() {
    printf("\n\t\tFichiers disponibles\n");
    DIR *d;
    struct dirent *dir; // Permet de se déplacer entre les dossiers
    d = opendir("data");

    if (d) {
        int fichier = 0;
        while ((dir = readdir(d)) != NULL) {
            if (strstr(dir->d_name, ".csv")) { // Recherche les .csv dans le dossier data/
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

    if(dataset_split_actuel) {
        printf("Repartition : Entrainement : %d échantillons / Test : %d échantillons\n", dataset_split_actuel->entrainement.nb_lignes, dataset_split_actuel->test.nb_lignes);
        afficher_datasets(&dataset_split_actuel->entrainement,"Jeu entrainement");
        afficher_datasets(&dataset_split_actuel->test,"Jeu test");
    }
}


void lancement_interface() {
    int choix; // Laisser le choix à l'utilisateur
    do {
        system("clear"); // Avoir un terminal propre

        printf("\n\t\t=== PERCEPTRON ===\n");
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
        printf("13. Quitter\n");


        printf("\nVotre choix : ");

        if(scanf("%d", &choix) != 1) { // Si autre chose qu'un nombre est mis dans le buffer
            clean_tab();
            continue;
        }
        clean_tab(); 

        switch(choix) { 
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
                if(dataset_actuel) {
                    dataset_stats(dataset_actuel); 
                } else {
                    printf("Veuillez charger un dataset d'abord.\n");
                }
                break;

            case 6: 
                if(dataset_actuel) {
                    plot_interactive_scatter(dataset_actuel); 
                } else { 
                    printf("Veuillez charger un dataset d'abord.\n");
                }
                break;
            
            case 7 :
                if(!dataset_actuel) {
                    printf("Dataset non chargé\n");
                } else {
                    if(modele_actuel) {
                        perceptron_free(modele_actuel); // On libere l'ancien modele
                        modele_actuel = NULL;
                    }

                    double lr;
                    printf("Le dataset contient %d classes et %d colonnes\n", dataset_actuel->nb_classes, dataset_actuel->nb_colonnes);

                    printf("Saisir le Taux d'Apprentissage (Learning Rate) : ");
                    scanf("%lf",&lr);

                    printf("Saisir le nombre d'epochs : ");
                    scanf("%d", &nb_epochs);

                    modele_actuel = perceptron_create(dataset_actuel->nb_colonnes, dataset_actuel->nb_classes, lr);
                    printf("Modele initalisé et prêt à être utilisé");
                }
                break;

            case 8 : 
                if(!modele_actuel) {
                    printf("\nPerceptron non initialisé\n");
                } else if (!dataset_split_actuel) {
                    printf("\nLe datset n'est pas divisé\n");
                } else {
                    printf("\nDemarrage de l'entrainement sur %d epochs\n",nb_epochs);

                    if(log_actuel) {
                        free(log_actuel);
                    }
                        log_actuel = train_perceptron(modele_actuel, &dataset_split_actuel->entrainement, &dataset_split_actuel->test, nb_epochs, &log_count);
                        printf("\nPrécision sur Entrainement : %.2f%%\n", log_actuel[log_count-1].train_accuracy * 100);
                        printf("Précision sur Test : %.2f%%\n", log_actuel[log_count-1].test_accuracy * 100);
                }
                break;
            
            case 9 :
                printf("\n\t\tGestion des modeles\n");
                printf("1. Sauvegarder le modèle\n");
                printf("2. Charger le modele\n");
                int sous_choix;
                do {
                    printf("Choix : ");
                    if(scanf("%d", &sous_choix) != 1) {
                        printf("Ce n'est pas un nombre valide.\n");
                        clean_tab();
                        sous_choix = 99;
                        continue;
                    }

                    if(sous_choix != 1 && sous_choix != 2) {
                        printf("Choix invalide\n");
                    }
                } while(sous_choix != 1 && sous_choix != 2);

                char nom_fichier[256];
                char chemin[512];
                if(sous_choix == 1) {
                    if(!modele_actuel){
                        printf("Aucun modèle en mémoire à sauvegarder\n");
                    } else {
                        printf("Nom du fichier de sauvegarde : ");
                        scanf("%255s",nom_fichier);
                        sprintf(chemin, "models/perceptron/%s.bin", nom_fichier);
                        perceptron_save(modele_actuel,chemin);
                        printf("Modèle sauvegardé dans %s",chemin);
                    }
                } else if(sous_choix == 2) {
                    printf("Nom du fichier à charger : ");
                    scanf("%255s", nom_fichier);
                    sprintf(chemin, "models/perceptron/%s.bin", nom_fichier);

                    Perceptron *p = perceptron_load(chemin);
                    if(p) {
                        if(modele_actuel) {
                            perceptron_free(modele_actuel);
                        }
                        
                        if(log_actuel) {
                            free(log_actuel);
                            log_actuel = NULL;
                        }
                        log_count = 0;

                        modele_actuel = p;
                        printf("Modèle chargé avec succès !\n");
                        printf("-> %d colonnes (features)\n", p->nb_colonnes);
                        printf("-> %d classes\n", p->nb_classes);
                        printf("-> Learning Rate : %lf\n", p->lr);

                        if(dataset_actuel && (dataset_actuel->nb_colonnes != p->nb_colonnes)) {
                            printf("Ce modèle n'est pas compatible avec le dataset actuel (%d vs %d colonnes)\n", p->nb_colonnes, dataset_actuel->nb_colonnes);
                        }
                    } else {
                        printf("Echec du chargement. Vérifiez que le fichier existe.\n");
                    }
                }
                break;

            case 10 :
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

                        printf("    %03d    |   %d   |   %d   | %s\n", i, attendu, prediction, (prediction == attendu) ? "Ok" : "Non");
                    }
                    double acc = (double)correct / total * 100;
                    printf("\nPrécision totale : %.2lf%% (%d/%d corrects)\n", acc, correct, total);
                }
                break;
            
            case 11 :
                if(!log_actuel || log_count == 0) {
                    printf("\nAucun historique. Lancez un entraînement (Option 8)\n");
                } else {
                    printf("\n\t\tHISTORIQUE ENTRAINEMENT(%d epochs)\n",log_count);
                    printf(" Epoch | Train Acc | Test Acc\n");

                    for(int i = 0; i < log_count; i++) {
                        printf("  %d  |   %5.1f%%   | %5.1f%%  \n", log_actuel[i].epoch, log_actuel[i].train_accuracy * 100.0, log_actuel[i].test_accuracy * 100.0);
                    }
                }
                break;

            case 12 :
                if(!dataset_actuel) {
                    printf("\nAucun dataset actuellement chargé\n"); 
                } else if (!modele_actuel) {
                    printf("\nAucun perceptron en mémoire\n");
                } else {
                    plot_interactive_boundary(dataset_actuel, modele_actuel); // Affiche la droite de décision 
                }
                break;
            
            case 13: 
                printf("Fermeture du programe...Au revoir !\n"); 
                break;

            default: 
                printf("Choix invalide. Veuillez réessayer\n");
        }

        if(choix != 13) {
            pause_console();
        }

    } while(choix != 13);
}