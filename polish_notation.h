#ifndef POLISH_NOTATION_H
#define POLISH_NOTATION_H
#include "stack.h"

void parse_number_or_variable(char* str, int* i, node** input_node);
int is_unar(char c, int k, node* node);
int is_operator(char c, char* operators);
void process_operator(char op, node** counting_stack, node** input_node);
void process_functions_and_operators(char* str, int len, node** counting_stack, node** input_node);
node* convert_to_polish(char* str, int len);
double execute_function(char func, double value);
double execute_operation(char op, double a, double b);
double calculate_result(node* input_node, double x);
#endif  // POLISH_NOTATION_H xd