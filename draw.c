#include "draw.h"

#include <math.h>
#include <stdio.h>

void draw(node* input_node, double(*func)(node* input_node, double x_input)) {
    char matrix[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            matrix[i][j] = '.';
        }
    }

    for (int i = 0; i < WIDTH; i++) {
        double x = X_MIN + (X_MAX - X_MIN) / WIDTH * i;

        double y = func(input_node, x);  // Here we need to write our function(complete!)

            int norm_y = (int)round(((y - Y_MIN) / (Y_MAX - Y_MIN)) * (HEIGHT - 1));  // normalization

        if (norm_y > 0 && norm_y < HEIGHT) {
            matrix[norm_y][i] = '*';
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(matrix[i][j]);
        }
        putchar('\n');
    }
}

