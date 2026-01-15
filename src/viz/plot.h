#ifndef PLOT_H
#define PLOT_H

#include "src/data/dataset.h"
#include "src/perceptron/perceptron.h"


void plot_dataset_2d(const Dataset *dataset, int f1, int f2);

void plot_decision_boundary(const Dataset *dataset, const Perceptron *p, int f1, int f2);

void plot_interactive_scatter(const Dataset *dataset);

void plot_interactive_boundary(const Dataset *dataset, const Perceptron *p);

void plot_save_frame(const Dataset *dataset, const Perceptron *p, int f1, int f2, int frame_id);

void generate_gif_from_frames(void);

#endif