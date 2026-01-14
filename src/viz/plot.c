#include <stdio.h>
#include <stdlib.h>
#include "plot.h"

/* --- 1. Export des données --- */
static void export_points(const Dataset *dataset, int f1, int f2) {
    FILE *f = fopen("points.dat", "w");
    if(!f) { perror("Erreur creation points.dat"); return; }

    for(int i = 0; i < dataset->nb_lignes; i++) {
        // On écrit : X, Y, et la Classe (qui servira pour la couleur)
        fprintf(f, "%f %f %d\n", dataset->x[i][f1], dataset->x[i][f2], dataset->y[i]);
    }
    fclose(f);
}

/* --- 2. Génération du script Gnuplot (SIMPLIFIÉ) --- */
static void generate_simple_scatter_script(const Dataset *dataset, int f1, int f2) {
    FILE *f = fopen("plot.gp", "w");
    if(!f) return;

    char *name1 = (dataset->feature_names) ? dataset->feature_names[f1] : "Axe X";
    char *name2 = (dataset->feature_names) ? dataset->feature_names[f2] : "Axe Y";

    fprintf(f,
        "set terminal png size 800,600\n"
        "set output 'plot.png'\n"
        "set title 'Nuage de points : %s vs %s'\n"
        "set xlabel '%s'\n"
        "set ylabel '%s'\n"
        "set grid\n"        
        "set key off\n"     
        "set palette defined (0 'blue', 1 'red', 2 'green')\n"
        "unset colorbox\n"  
        "plot 'points.dat' using 1:2:3 with points pt 7 ps 1.5 lc palette\n",
        name1, name2, name1, name2
    );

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

/* --- 3. Fonctions Publiques --- */

void plot_dataset_2d(const Dataset *dataset, int f1, int f2) {
    export_points(dataset, f1, f2);
    generate_simple_scatter_script(dataset, f1, f2);
    system("gnuplot plot.gp");
}

// Fonction Interactive
void plot_interactive_scatter(const Dataset *dataset) {
    if (dataset->nb_colonnes < 2) {
        printf("Erreur: Pas assez de colonnes.\n");
        return;
    }

    int f1 = 0, f2 = 1;

    if (dataset->nb_colonnes > 2) {
        printf("\n=== Selection des axes ===\n");
        for (int i = 0; i < dataset->nb_colonnes; i++) {
            char *name = (dataset->feature_names) ? dataset->feature_names[i] : "Inconnu";
            printf("[%d] : %s\n", i, name);
        }

        // Boucle X
        while (1) {
            printf("Axe X (index) : ");
            if (scanf("%d", &f1) == 1 && f1 >= 0 && f1 < dataset->nb_colonnes) break;
            while (getchar() != '\n'); 
        }
        // Boucle Y
        while (1) {
            printf("Axe Y (index) : ");
            if (scanf("%d", &f2) == 1 && f2 >= 0 && f2 < dataset->nb_colonnes && f1 != f2) break;
            printf("Invalide ou identique a X.\n");
            while (getchar() != '\n');
        }
    }

    printf("Generation du graphique (%d vs %d)...\n", f1, f2);
    plot_dataset_2d(dataset, f1, f2);
    open_image();
}

// Redirections pour compatibilité (si appelées par main ou perceptron)
void plot_interactive_boundary(const Dataset *dataset, const Perceptron *p) {
    (void)p; // Evite le warning "unused parameter"
    plot_interactive_scatter(dataset);
}

void plot_decision_boundary(const Dataset *dataset, const Perceptron *p, int f1, int f2) {
    (void)p;
    plot_dataset_2d(dataset, f1, f2);
}