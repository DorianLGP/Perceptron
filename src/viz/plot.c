#include <stdio.h>
#include <stdlib.h>
#include "plot.h"

// Couleurs Gnuplot
static const char *colors[] = {"'blue'", "'red'", "'green'", "'cyan'", "'magenta'", "'yellow'"};
#define MAX_CLASSES_PLOT 10

/* --- 1. Export des Points séparés par classe --- */
static void export_points_split(const Dataset *dataset, int f1, int f2) {
    FILE *files[MAX_CLASSES_PLOT] = {NULL};
    char filename[64];

    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        sprintf(filename, "points_c%d.dat", c);
        files[c] = fopen(filename, "w");
    }

    for(int i = 0; i < dataset->nb_lignes; i++) {
        int label = dataset->y[i];
        if (label < MAX_CLASSES_PLOT && files[label]) {
            fprintf(files[label], "%f %f\n", dataset->x[i][f1], dataset->x[i][f2]);
        }
    }

    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        if (files[c]) fclose(files[c]);
    }
}

/* --- 2. Export de la Grille (Avec moyennes pour les axes ignorés) --- */
static void export_decision_grid(const Dataset *dataset, const Perceptron *p, int f1, int f2) {
    FILE *f = fopen("boundary_grid.dat", "w");
    if(!f) return;

    // A. Calcul des bornes
    double min1 = dataset->x[0][f1], max1 = min1;
    double min2 = dataset->x[0][f2], max2 = min2;

    for (int i = 0; i < dataset->nb_lignes; i++) {
        if (dataset->x[i][f1] < min1) min1 = dataset->x[i][f1];
        if (dataset->x[i][f1] > max1) max1 = dataset->x[i][f1];
        if (dataset->x[i][f2] < min2) min2 = dataset->x[i][f2];
        if (dataset->x[i][f2] > max2) max2 = dataset->x[i][f2];
    }
    double margin1 = (max1 - min1) * 0.1; double margin2 = (max2 - min2) * 0.1;
    min1 -= margin1; max1 += margin1; min2 -= margin2; max2 += margin2;

    // B. Moyennes
    double *means = calloc(dataset->nb_colonnes, sizeof(double));
    for (int j = 0; j < dataset->nb_colonnes; j++) {
        double sum = 0.0;
        for (int i = 0; i < dataset->nb_lignes; i++) sum += dataset->x[i][j];
        means[j] = sum / dataset->nb_lignes;
    }

    // C. Grille
    int resolution = 150;
    double *x_vec = malloc(p->nb_colonnes * sizeof(double));

    for (int i = 0; i <= resolution; i++) {
        double a = min1 + (i * (max1 - min1) / resolution);
        for (int j = 0; j <= resolution; j++) {
            double b = min2 + (j * (max2 - min2) / resolution);
            
            for(int k=0; k<p->nb_colonnes; k++) x_vec[k] = means[k];
            x_vec[f1] = a;
            x_vec[f2] = b;

            fprintf(f, "%f %f %d\n", a, b, perceptron_predict(p, x_vec));
        }
        fprintf(f, "\n");
    }

    free(x_vec);
    free(means);
    fclose(f);
}

/* --- 3. Script Gnuplot (CORRIGÉ : Appels séparés pour éviter les warnings) --- */
static void generate_2d_plot_script(const Dataset *dataset, int f1, int f2) {
    FILE *f = fopen("plot.gp", "w");
    if(!f) return;

    char *name1 = (dataset->feature_names) ? dataset->feature_names[f1] : "Axe X";
    char *name2 = (dataset->feature_names) ? dataset->feature_names[f2] : "Axe Y";

    // 1. Configuration globale
    fprintf(f, "set terminal png size 1000,800 enhanced font 'Arial,12'\n");
    fprintf(f, "set output 'plot.png'\n");
    
    // 2. Titres (Ici on passe les arguments proprement)
    fprintf(f, "set title 'Visualisation : %s vs %s'\n", name1, name2);
    fprintf(f, "set xlabel '%s'\n", name1);
    fprintf(f, "set ylabel '%s'\n", name2);

    // 3. Paramètres visuels
    fprintf(f, "set grid\nset key off\n");
    
    // 4. Extraction des contours (La Droite)
    fprintf(f, "set view map\nunset surface\nset contour base\n");
    fprintf(f, "set cntrparam levels discrete 0.5, 1.5, 2.5\n");
    fprintf(f, "set table 'contours.txt'\n");
    fprintf(f, "splot 'boundary_grid.dat' using 1:2:3 notitle\n");
    fprintf(f, "unset table\n");
    
    // 5. Commande PLOT (La Droite + Les Points)
    fprintf(f, "plot 'contours.txt' with lines lw 4 lc rgb 'black' notitle, \\\n");

    // Ajout dynamique des fichiers de points par classe
    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        fprintf(f, "     'points_c%d.dat' with points pt 7 ps 3.0 lc rgb %s notitle", 
                c, colors[c % 6]);
        
        // Ajoute une virgule si ce n'est pas le dernier élément
        if (c < dataset->nb_classes - 1 && c < MAX_CLASSES_PLOT - 1) {
            fprintf(f, ", \\\n");
        }
    }
    fprintf(f, "\n");

    fclose(f);
}

static void open_image() {
    printf("Graphique enregistre dans 'plot.png'. Ouverture...\n");
    #ifdef _WIN32
        system("start plot.png");
    #elif __APPLE__
        system("open plot.png");
    #else
        system("xdg-open plot.png"); 
    #endif
}

/* --- Fonctions Publiques --- */

void plot_decision_boundary(const Dataset *dataset, const Perceptron *p, int f1, int f2) {
    export_points_split(dataset, f1, f2);
    export_decision_grid(dataset, p, f1, f2);
    generate_2d_plot_script(dataset, f1, f2);
    system("gnuplot plot.gp");
}

void plot_interactive_boundary(const Dataset *dataset, const Perceptron *p) {
    if (dataset->nb_colonnes < 2) return;
    int f1 = 0, f2 = 1;

    // Vide le buffer clavier
    int c; while ((c = getchar()) != '\n' && c != EOF);

    if (dataset->nb_colonnes > 2) {
        printf("\n=== Selection des axes ===\n");
        for (int i = 0; i < dataset->nb_colonnes; i++) {
            printf("[%d] : %s\n", i, (dataset->feature_names) ? dataset->feature_names[i] : "Inconnu");
        }

        while (1) {
            printf("Axe X (0-%d) : ", dataset->nb_colonnes - 1);
            if (scanf("%d", &f1) == 1 && f1 >= 0 && f1 < dataset->nb_colonnes) break;
            while (getchar() != '\n');
        }
        while (1) {
            printf("Axe Y (0-%d) : ", dataset->nb_colonnes - 1);
            if (scanf("%d", &f2) == 1 && f2 >= 0 && f2 < dataset->nb_colonnes && f1 != f2) break;
            printf("Invalide.\n");
            while (getchar() != '\n');
        }
    }
    printf("Generation : Points + Droite (%d vs %d)...\n", f1, f2);
    plot_decision_boundary(dataset, p, f1, f2);
    open_image();
    // Nettoyage
    system("rm points_c*.dat boundary_grid.dat contours.txt plot.gp");
}

void plot_dataset_2d(const Dataset *d, int f1, int f2) { (void)d; (void)f1; (void)f2; }
void plot_interactive_scatter(const Dataset *d) { (void)d; }