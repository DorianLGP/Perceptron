#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../viz/plot.h"

// Couleurs Gnuplot
static const char *colors[] = {"'blue'", "'red'", "'green'", "'cyan'", "'magenta'", "'yellow'"};
#define MAX_CLASSES_PLOT 10

static void export_points_split(const Dataset *dataset, int f1, int f2) {
    FILE *files[MAX_CLASSES_PLOT] = {NULL};
    char filename[64];

    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        sprintf(filename, "points_c%d.dat", c);
        files[c] = fopen(filename, "w");
    }

    // Répartit les points dans les bons fichiers
    for(int i = 0; i < dataset->nb_lignes; i++) {
        int label = dataset->y[i];
        if (label < MAX_CLASSES_PLOT && files[label]) {
            fprintf(files[label], "%f %f\n", dataset->x[i][f1], dataset->x[i][f2]);
        }
    }

    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        if (files[c]) {
            fclose(files[c]);
        }
    }
}

/* Export de la Grille de décision */
static void export_decision_grid(const Dataset *dataset, const Perceptron *p, int f1, int f2) {
    FILE *f = fopen("boundary_grid.dat", "w");
    if(!f) return;

    // A. Calcul des bornes (min/max) pour le zoom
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

    // B. Moyennes des autres colonnes 
    double *means = calloc(dataset->nb_colonnes, sizeof(double));
    if (!means) { 
        fclose(f); 
        return; 
    } 

    for (int j = 0; j < dataset->nb_colonnes; j++) {
        double sum = 0.0;
        for (int i = 0; i < dataset->nb_lignes; i++) {
            sum += dataset->x[i][j];
        }
        means[j] = sum / dataset->nb_lignes;
    }

    // C. Génération de la grille
    int resolution = 150;
    double *x_vec = malloc(p->nb_colonnes * sizeof(double));
    if (!x_vec) { 
        free(means); 
        fclose(f); 
        return; 
    } 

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


/* Script pour la Frontière de Décision et Points */
static void generate_boundary_script(const Dataset *dataset, int f1, int f2) {
    FILE *f = fopen("plot.gp", "w");
    if(!f) return;

    char *name1 = (dataset->feature_names) ? dataset->feature_names[f1] : "Axe X";
    char *name2 = (dataset->feature_names) ? dataset->feature_names[f2] : "Axe Y";

    fprintf(f, "set terminal png size 1000,800 enhanced font 'Arial,12'\n");
    fprintf(f, "set output 'plot_boundary.png'\n");
    
    fprintf(f, "set title 'Frontière de Décision : %s et %s'\n", name1, name2);
    fprintf(f, "set xlabel '%s'\n", name1);
    fprintf(f, "set ylabel '%s'\n", name2);
    fprintf(f, "set grid\nset key off\n");
    
    // Configuration de la carte de chaleur / contours pour la frontière
    fprintf(f, "set view map\nunset surface\nset contour base\n");
    fprintf(f, "set cntrparam levels discrete 0.5, 1.5, 2.5\n");
    fprintf(f, "set table 'contours.txt'\n");
    fprintf(f, "splot 'boundary_grid.dat' using 1:2:3 notitle\n");
    fprintf(f, "unset table\n");
    
    // Plot final : Lignes de contours + Points
    fprintf(f, "plot 'contours.txt' with lines lw 4 lc rgb 'black' notitle, \\\n");

    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        fprintf(f, "     'points_c%d.dat' with points pt 7 ps 2.0 lc rgb %s title 'Classe %d'", 
                c, colors[c % 6], c);
        if (c < dataset->nb_classes - 1 && c < MAX_CLASSES_PLOT - 1) fprintf(f, ", \\\n");
    }
    fprintf(f, "\n");
    fclose(f);
}

/* Script pour le Nuage de points SIMPLE (Option 6) */
static void generate_scatter_script(const Dataset *dataset, int f1, int f2) {
    FILE *f = fopen("plot_scatter.gp", "w");
    if(!f) return;

    char *name1 = (dataset->feature_names) ? dataset->feature_names[f1] : "Axe X";
    char *name2 = (dataset->feature_names) ? dataset->feature_names[f2] : "Axe Y";

    fprintf(f, "set terminal png size 1000,800 enhanced font 'Arial,12'\n");
    fprintf(f, "set output 'plot_scatter.png'\n");
    
    fprintf(f, "set title 'Visualisation Données : %s vs %s'\n", name1, name2);
    fprintf(f, "set xlabel '%s'\n", name1);
    fprintf(f, "set ylabel '%s'\n", name2);
    fprintf(f, "set grid\nset key top right\n");
    
    // Plot final : Juste les points
    fprintf(f, "plot ");
    for (int c = 0; c < dataset->nb_classes && c < MAX_CLASSES_PLOT; c++) {
        fprintf(f, "'points_c%d.dat' with points pt 7 ps 2.0 lc rgb %s title 'Classe %d'", 
                c, colors[c % 6], c);
        if (c < dataset->nb_classes - 1 && c < MAX_CLASSES_PLOT - 1) fprintf(f, ", \\\n     ");
    }
    fprintf(f, "\n");
    fclose(f);
}

/* Fonction pour ouvrir l'image (Version Linux uniquement) */
static void open_image(const char *filename) {
    printf("Graphique généré : %s. Ouverture...\n", filename);
    char command[256];
    
    // Sur Linux, xdg-open est la commande standard pour ouvrir un fichier avec l'app par défaut
    snprintf(command, sizeof(command), "xdg-open %s", filename); 
    system(command);
}

/* OPTION 12 : Frontière de décision */
void plot_interactive_boundary(const Dataset *dataset, const Perceptron *p) {
    if (dataset->nb_colonnes < 2) {
        printf("Pas assez de colonnes pour afficher (min 2).\n");
        return;
    }
    
    int f1 = 0, f2 = 1;

    int c; 
    while ((c = getchar()) != '\n' && c != EOF);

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
    
    // 1. Export données
    export_points_split(dataset, f1, f2);
    export_decision_grid(dataset, p, f1, f2);
    
    // 2. Génération script et exécution
    generate_boundary_script(dataset, f1, f2);
    system("gnuplot plot.gp");
    
    // 3. Ouverture
    open_image("plot_boundary.png");
    
    // 4. Nettoyage (Version Linux : rm)
    system("rm points_c*.dat boundary_grid.dat contours.txt plot.gp");
}

/* OPTION 6 : Nuage de points simple */
void plot_interactive_scatter(const Dataset *dataset) {
    if (!dataset || dataset->nb_colonnes < 2) {
        printf("Dataset invalide ou pas assez de colonnes.\n");
        return;
    }

    int f1 = 0, f2 = 1;

    // Vide buffer
    int c; 
    while ((c = getchar()) != '\n' && c != EOF);

    if (dataset->nb_colonnes > 2) {
        printf("\n=== Visualisation 2D (Scatter Plot) ===\n");
        for (int i = 0; i < dataset->nb_colonnes; i++) {
            printf("[%d] : %s\n", i, (dataset->feature_names) ? dataset->feature_names[i] : "Inconnu");
        }

        printf("Axe X (0-%d) : ", dataset->nb_colonnes - 1);
        scanf("%d", &f1);
        
        printf("Axe Y (0-%d) : ", dataset->nb_colonnes - 1);
        scanf("%d", &f2);
    }

    printf("Génération du graphique des points (%d vs %d)...\n", f1, f2);

    // 1. Export des points seulement
    export_points_split(dataset, f1, f2);

    // 2. Génération script SIMPLE et exécution
    generate_scatter_script(dataset, f1, f2);
    system("gnuplot plot_scatter.gp");

    // 3. Ouverture
    open_image("plot_scatter.png");

    // 4. Nettoyage (Version Linux : rm)
    system("rm points_c*.dat plot_scatter.gp");
}

void plot_dataset_2d(const Dataset *d, int f1, int f2) {
    if(!d) return;
    export_points_split(d, f1, f2);
    generate_scatter_script(d, f1, f2);
    system("gnuplot plot_scatter.gp");
    open_image("plot_scatter.png");
}