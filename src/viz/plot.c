#include <stdlib.h>
#include "plot.h"

static void export_decision_grid(const Dataset *dataset, const Perceptron *p, int f1, int f2) {
    FILE *f = fopen("boundary.dat", "w");

    double min1 = dataset->X[0][f1], max1 = min1;
    double min2 = dataset->X[0][f2], max2 = min2;

    for (int i = 0; i < dataset->n_samples; i++) {
        if (dataset->X[i][f1] < min1) min1 = dataset->X[i][f1];
        if (dataset->X[i][f1] > max1) max1 = dataset->X[i][f1];
        if (dataset->X[i][f2] < min2) min2 = dataset->X[i][f2];
        if (dataset->X[i][f2] > max2) max2 = dataset->X[i][f2];
    }

    double step1 = (max1 - min1) / 100.0;
    double step2 = (max2 - min2) / 100.0;

    double x[p->n_features];

    for (double a = min1; a <= max1; a += step1) {
        for (double b = min2; b <= max2; b += step2) {
            for (int k = 0; k < p->n_features; k++)
                x[k] = 0.0;

            x[f1] = a;
            x[f2] = b;

            int cls = perceptron_predict(p, x);
            fprintf(f, "%f %f %d\n", a, b, cls);
        }
        fprintf(f, "\n");
    }

    fclose(f);
}

static void generate_gnuplot_script(void) {
    FILE *f = fopen("plot.gp", "w");

    fprintf(f,
        "set terminal png size 800,600\n"
        "set output 'plot.png'\n"
        "set title 'Perceptron - Frontière de décision'\n"
        "set xlabel 'Feature 1'\n"
        "set ylabel 'Feature 2'\n"
        "set palette defined (0 'blue', 1 'red', 2 'green')\n"
        "plot 'boundary.dat' using 1:2:3 with image notitle, \\\n"
        "     'points.dat' using 1:2:3 with points pt 7 ps 1 palette title 'Données'\n"
    );

    fclose(f);
}


void plot_dataset_2d(const Dataset *dataset, int f1, int f2) {
    export_points(dataset, f1, f2);
    generate_gnuplot_script();
    system("gnuplot plot.gp");
}

void plot_decision_boundary(const Dataset *dataset, const Perceptron *p, int f1, int f2) {
    export_points(dataset, f1, f2);
    export_decision_grid(dataset, p, f1, f2);
    generate_gnuplot_script();
    system("gnuplot plot.gp");
}
