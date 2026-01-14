#include <stdio.h>
#include <stdlib.h>
#include "plot.h"

static void export_points(const Dataset *dataset, int f1, int f2) {
    FILE *f = fopen("points.dat", "w");
    if(!f) return;

    for(int i = 0; i < dataset->nb_lignes; i++) {
        fprintf(f, "%f %f %d\n", dataset->x[i][f1], dataset->x[i][f2], dataset->y[i]);
    }
    fclose(f);
}

static void export_decision_grid(const Dataset *dataset, const Perceptron *p, int f1, int f2) {
    FILE *f = fopen("boundary.dat", "w");
    if(!f) return;

    double min1 = dataset->x[0][f1], max1 = min1;
    double min2 = dataset->x[0][f2], max2 = min2;

    for (int i = 0; i < dataset->nb_lignes; i++) {
        if (dataset->x[i][f1] < min1) min1 = dataset->x[i][f1];
        if (dataset->x[i][f1] > max1) max1 = dataset->x[i][f1];
        if (dataset->x[i][f2] < min2) min2 = dataset->x[i][f2];
        if (dataset->x[i][f2] > max2) max2 = dataset->x[i][f2];
    }

    double margin1 = (max1 - min1) * 0.1;
    double margin2 = (max2 - min2) * 0.1;
    min1 -= margin1; max1 += margin1;
    min2 -= margin2; max2 += margin2;

    double step1 = (max1 - min1) / 100.0;
    double step2 = (max2 - min2) / 100.0;

    double *x_vec = calloc(p->nb_colonnes, sizeof(double));

    for (double a = min1; a <= max1; a += step1) {
        for (double b = min2; b <= max2; b += step2) {
            x_vec[f1] = a;
            x_vec[f2] = b;
            int cls = perceptron_predict(p, x_vec);
            fprintf(f, "%f %f %d\n", a, b, cls);
        }
        fprintf(f, "\n");
    }

    free(x_vec);
    fclose(f);
}

static void generate_gnuplot_script(const Dataset *dataset, int f1, int f2) {
    FILE *f = fopen("plot.gp", "w");
    if(!f) return;

    char *name1 = (dataset->feature_names) ? dataset->feature_names[f1] : "Feature X";
    char *name2 = (dataset->feature_names) ? dataset->feature_names[f2] : "Feature Y";

    fprintf(f,
        "set terminal png size 800,600\n"
        "set output 'plot.png'\n"
        "set title 'Decision Boundary: %s vs %s'\n"
        "set xlabel '%s'\n"
        "set ylabel '%s'\n"
        "set view map\n"
        "set palette defined (0 '#1f77b4', 1 '#ff7f0e', 2 '#2ca02c')\n"
        "plot 'boundary.dat' using 1:2:3 with image notitle, \\\n"
        "     'points.dat' using 1:2:3 with points pt 7 ps 1.5 palette title 'Data'\n",
        name1, name2, name1, name2
    );

    fclose(f);
}


void plot_dataset_2d(const Dataset *dataset, int f1, int f2) {
    export_points(dataset, f1, f2);
    generate_gnuplot_script(dataset, f1, f2);
    system("gnuplot plot.gp");
}

void plot_decision_boundary(const Dataset *dataset, const Perceptron *p, int f1, int f2) {
    export_points(dataset, f1, f2);
    export_decision_grid(dataset, p, f1, f2);
    generate_gnuplot_script(dataset, f1, f2);
    system("gnuplot plot.gp");
}

void plot_interactive_boundary(const Dataset *dataset, const Perceptron *p) {
    int f1 = 0;
    int f2 = 1;

    if (dataset->nb_colonnes > 2) {
        printf(" Selection des axes pour le graphique\n");
        printf("Le dataset contient %d colonnes. Choisissez-en 2 pour la visualisation.\n", dataset->nb_colonnes);

        // Affiche la liste des colonnes
        for (int i = 0; i < dataset->nb_colonnes; i++) {
            char *name = (dataset->feature_names) ? dataset->feature_names[i] : "Inconnu";
            printf("[%d] : %s\n", i, name);
        }

        while (1) {
            printf("Entrez l'index pour l'axe X : ");
            if (scanf("%d", &f1) == 1 && f1 >= 0 && f1 < dataset->nb_colonnes) {
                break;
            }
            printf("Erreur : Index invalide. Reessayez.\n");

            int c; 
            while ((c = getchar()) != '\n' && c != EOF); 
        }

        // Boucle de saisie pour Y
        while (1) {
            printf("Entrez l'index pour l'axe Y : ");
            if (scanf("%d", &f2) == 1 && f2 >= 0 && f2 < dataset->nb_colonnes) {
                if (f1 != f2) break;
                else printf("Erreur : Choisissez un index different de X.\n");
            } else {
                printf("Erreur : Index invalide.\n");
            }
            int c; 
            while ((c = getchar()) != '\n' && c != EOF);
        }

        printf("Generation du graphique...\n");
        plot_decision_boundary(dataset, p, f1, f2);
    
        printf("Ouverture du graphique...\n");
    system("xdg-open plot.png"); 
}

    printf("Generation du graphique (%d vs %d)...\n", f1, f2);
    plot_decision_boundary(dataset, p, f1, f2);
    printf("Graphique enregistre dans 'plot.png'.\n");
}