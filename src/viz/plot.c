#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../viz/plot.h"


// Définition des couleurs fixes pour distinguer les classes (0=bleu, 1=rouge)
static const char *colors[] = {"'blue'", "'red'", "'green'"};
#define MAX_CLASSES_PLOT 10 

static void export_points_split(const Dataset *dataset, int f1, int f2) {
    FILE *files[MAX_CLASSES_PLOT] = {NULL};
    char filename[64];

    // On ouvre un fichier temporaire pour chaque classe possible
    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        sprintf(filename, "points_c%d.dat", c); 
        files[c] = fopen(filename, "w");
    }

    // On parcourt chaque ligne du dataset pour l'envoyer dans le bon fichier
    for(int i = 0; i < dataset->nb_lignes; i++) {
        int label = dataset->y[i]; 
        
        // Si le fichier existe, on écrit les coordonnées X et Y dedans
        if (label < MAX_CLASSES_PLOT && files[label]) {
            fprintf(files[label], "%f %f\n", dataset->x[i][f1], dataset->x[i][f2]);
        }
    }

    // Fermeture des fichiers
    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        if (files[c]) {
            fclose(files[c]);
        }
    }
}

// Calcul de la frontière 
static void export_decision_grid(const Dataset *dataset, const Perceptron *p, int f1, int f2) {
    FILE *f = fopen("boundary_grid.dat", "w");
    if(!f) return;

    // On cherche la valeur min et max des données pour cadrer le graphique
    double min1 = dataset->x[0][f1], max1 = min1;
    double min2 = dataset->x[0][f2], max2 = min2;

    for (int i = 0; i < dataset->nb_lignes; i++) {
        if (dataset->x[i][f1] < min1) min1 = dataset->x[i][f1];
        if (dataset->x[i][f1] > max1) max1 = dataset->x[i][f1];
        if (dataset->x[i][f2] < min2) min2 = dataset->x[i][f2];
        if (dataset->x[i][f2] > max2) max2 = dataset->x[i][f2];
    }
    
    // On ajoute une petite marge de 10% autour pour que les points ne touchent pas le bord
    double margin1 = (max1 - min1) * 0.1; double margin2 = (max2 - min2) * 0.1;
    min1 -= margin1; max1 += margin1; min2 -= margin2; max2 += margin2;

    // 
    double *means = calloc(dataset->nb_colonnes, sizeof(double));
    if (!means) { fclose(f); return; } 

    for (int j = 0; j < dataset->nb_colonnes; j++) {
        double sum = 0.0;
        for (int i = 0; i < dataset->nb_lignes; i++) {
            sum += dataset->x[i][j];
        }
        means[j] = sum / dataset->nb_lignes;
    }

    // Création de la grille
    int resolution = 150; 
    double *x_vec = malloc(p->nb_colonnes * sizeof(double));
    
    // Double boucle pour parcourir toute la surface du graphique (comme des pixels)
    for (int i = 0; i <= resolution; i++) {
        double a = min1 + (i * (max1 - min1) / resolution); // Coordonnée X actuelle
        for (int j = 0; j <= resolution; j++) {
            double b = min2 + (j * (max2 - min2) / resolution); // Coordonnée Y actuelle
            
            // On prépare le vecteur d'entrée pour le perceptron
            for(int k=0; k<p->nb_colonnes; k++) x_vec[k] = means[k]; // On met les moyennes partout
            x_vec[f1] = a; // Sauf sur l'axe X choisi
            x_vec[f2] = b; // Et l'axe Y choisi

            // On écrit : X, Y, et la prédiction (0 ou 1)
            fprintf(f, "%f %f %d\n", a, b, perceptron_predict(p, x_vec));
        }
        fprintf(f, "\n"); // Saut de ligne nécessaire pour le format Gnuplot
    }

    free(x_vec);
    free(means);
    fclose(f);
}

/* * ÉTAPE 3 : Écriture de la "recette" pour Gnuplot
 * On génère un fichier script (.gp) qui contient les commandes que Gnuplot va exécuter.
 */
static void generate_boundary_script(const Dataset *dataset, int f1, int f2) {
    FILE *f = fopen("plot.gp", "w");
    if(!f) return;

    // Récupération des noms des colonnes pour les afficher sur les axes
    char *name1 = (dataset->feature_names) ? dataset->feature_names[f1] : "Axe X";
    char *name2 = (dataset->feature_names) ? dataset->feature_names[f2] : "Axe Y";

    // Configuration de base de l'image (taille, police, titre)
    fprintf(f, "set terminal png size 1000,800 enhanced font 'Arial,12'\n");
    fprintf(f, "set output 'plot_boundary.png'\n");
    fprintf(f, "set title 'Frontière de Décision : %s et %s'\n", name1, name2);
    fprintf(f, "set xlabel '%s'\n", name1);
    fprintf(f, "set ylabel '%s'\n", name2);
    fprintf(f, "set grid\nset key off\n");
    
    // Configuration avancée pour dessiner des zones de couleur (contours)
    fprintf(f, "set view map\nunset surface\nset contour base\n");
    fprintf(f, "set cntrparam levels discrete 0.5, 1.5, 2.5\n"); // Niveaux de découpage
    fprintf(f, "set table 'contours.txt'\n");
    fprintf(f, "splot 'boundary_grid.dat' using 1:2:3 notitle\n"); // On lit la grille générée avant
    fprintf(f, "unset table\n");
    
    // COMMANDE FINALE DE DESSIN :
    // 1. Dessiner les lignes noires (frontières)
    // 2. Dessiner les points par dessus (fichiers points_c0, points_c1...)
    fprintf(f, "plot 'contours.txt' with lines lw 4 lc rgb 'black' notitle, \\\n");

    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        fprintf(f, "     'points_c%d.dat' with points pt 7 ps 2.0 lc rgb %s title 'Classe %d'", 
                c, colors[c % 6], c);
        // Ajout d'une virgule si ce n'est pas le dernier élément
        if (c < dataset->nb_classes - 1 && c < MAX_CLASSES_PLOT - 1) fprintf(f, ", \\\n");
    }
    fprintf(f, "\n");
    fclose(f);
}

/* Version simplifiée du script (juste les points, pas de frontière) */
static void generate_scatter_script(const Dataset *dataset, int f1, int f2) {
    FILE *f = fopen("plot_scatter.gp", "w");
    if(!f) return;

    char *name1 = (dataset->feature_names) ? dataset->feature_names[f1] : "Axe X";
    char *name2 = (dataset->feature_names) ? dataset->feature_names[f2] : "Axe Y";

    fprintf(f, "set terminal png size 1000,800 enhanced font 'Arial,12'\n");
    fprintf(f, "set output 'plot_scatter.png'\n");
    fprintf(f, "set title 'Visualisation Données : %s vs %s'\n", name1, name2);
    fprintf(f, "set grid\nset key top right\n");
    
    // On dessine juste les points de chaque classe
    fprintf(f, "plot ");
    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        fprintf(f, "'points_c%d.dat' with points pt 7 ps 2.0 lc rgb %s title 'Classe %d'", 
                c, colors[c % 6], c);
        if (c < dataset->nb_classes - 1 && c < MAX_CLASSES_PLOT - 1) fprintf(f, ", \\\n     ");
    }
    fprintf(f, "\n");
    fclose(f);
}

/* Helper : Ouvre l'image avec le visualiseur par défaut de Linux */
static void open_image(const char *filename) {
    printf("Graphique généré : %s. Ouverture...\n", filename);
    char command[256];
    snprintf(command, sizeof(command), "xdg-open %s", filename); 
    system(command); // Exécute la commande comme si on était dans le terminal
}

/* * FONCTION PRINCIPALE 1 : Afficher la frontière de décision
 * C'est la fonction appelée par le menu principal.
 */
void plot_interactive_boundary(const Dataset *dataset, const Perceptron *p) {
    if (dataset->nb_colonnes < 2) {
        printf("Pas assez de colonnes pour afficher (min 2).\n");
        return;
    }
    
    int f1 = 0, f2 = 1; // Par défaut : colonnes 0 et 1

    // Nettoyage du buffer clavier (évite les bugs si l'utilisateur a tapé trop de trucs avant)
    int c; while ((c = getchar()) != '\n' && c != EOF);

    // Demande à l'utilisateur quels axes il veut voir
    if (dataset->nb_colonnes > 2) {
        printf("\n\tChoix des axes pour la Frontière \n");
        for (int i = 0; i < dataset->nb_colonnes; i++) {
            printf("[%d] : %s\n", i, (dataset->feature_names) ? dataset->feature_names[i] : "Inconnu");
        }

        printf("Axe X (0-%d) : ", dataset->nb_colonnes - 1);
        scanf("%d", &f1);
        
        printf("Axe Y (0-%d) : ", dataset->nb_colonnes - 1);
        scanf("%d", &f2);
    }
    
    printf("Génération de la frontière (%d et %d)...\n", f1, f2);
    
    // --- L'ORCHESTRATION ---
    // 1. On crée les fichiers de points
    export_points_split(dataset, f1, f2);
    // 2. On crée le fichier de grille (la frontière)
    export_decision_grid(dataset, p, f1, f2);
    
    // 3. On crée le script Gnuplot et on le lance
    generate_boundary_script(dataset, f1, f2);
    system("gnuplot plot.gp");
    
    // 4. On ouvre le résultat
    open_image("plot_boundary.png");
    
    // 5. On fait le ménage (supprime les fichiers temporaires)
    system("rm points_c*.dat boundary_grid.dat contours.txt plot.gp");
}

/* * FONCTION PRINCIPALE 2 : Nuage de points simple (Scatter Plot)
 * Même logique que la précédente, mais sans calculer la frontière.
 */
void plot_interactive_scatter(const Dataset *dataset) {
    if (!dataset || dataset->nb_colonnes < 2) {
        printf("Dataset invalide ou pas assez de colonnes.\n");
        return;
    }

    int f1 = 0, f2 = 1;

    int c; while ((c = getchar()) != '\n' && c != EOF);

    if (dataset->nb_colonnes > 2) {
        printf("\n=== Visualisation 2D (Scatter Plot) ===\n");
        // ... (Code de choix des axes identique à ci-dessus) ...
        for (int i = 0; i < dataset->nb_colonnes; i++) {
            printf("[%d] : %s\n", i, (dataset->feature_names) ? dataset->feature_names[i] : "Inconnu");
        }
        printf("Axe X (0-%d) : ", dataset->nb_colonnes - 1); scanf("%d", &f1);
        printf("Axe Y (0-%d) : ", dataset->nb_colonnes - 1); scanf("%d", &f2);
    }

    printf("Génération du graphique des points (%d vs %d)...\n", f1, f2);

    // 1. Export des points
    export_points_split(dataset, f1, f2);

    // 2. Génération script SIMPLE et exécution
    generate_scatter_script(dataset, f1, f2);
    system("gnuplot plot_scatter.gp");

    // 3. Ouverture
    open_image("plot_scatter.png");

    // 4. Nettoyage
    system("rm points_c*.dat plot_scatter.gp");
}

void plot_dataset_2d(const Dataset *d, int f1, int f2) {
    if(!d) return;
    export_points_split(d, f1, f2);
    generate_scatter_script(d, f1, f2);
    system("gnuplot plot_scatter.gp");
    open_image("plot_scatter.png");
}