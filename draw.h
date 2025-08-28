#ifndef GRAPH
#define GRAPH

#include "stack.h"

#define M_PI 3.14159265358979323846

#define WIDTH 80
#define HEIGHT 25
#define X_MAX (4 * M_PI)
#define X_MIN 0
#define Y_MAX 1
#define Y_MIN -1

void draw(node* input_node, double(*func)(node* input_node, double x));


#endif
