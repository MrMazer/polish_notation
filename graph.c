
#include <math.h>
#include <stdio.h>
#include "stack.h"
#include "string.h"
#include "parser.h"
#include "draw.h"
#include "polish_notation.h"
#define WIDTH 80
#define HEIGHT 25
#define X_MAX (4 * M_PI)
#define X_MIN 0
#define Y_MAX 1
#define Y_MIN -1

int main() {
    char* str;
    int len, exit_status;
    node* input_node;

    exit_status = input(&str, &len);
    if (exit_status == 1) {
        exit_status = format(str, &len);
        if (exit_status == 1) {
            input_node = convert_to_polish(str, len);
            node* prev = get_prev(input_node);
            draw(prev, calculate_result);
            destroy(&input_node);
        }
    }
    if(str!=NULL)free(str);
    if (exit_status == 0) {
        printf("n/a");
    }
    return 0;
}
