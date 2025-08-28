#include "stack.h"
#include <stdio.h>
#include <string.h>
#include "polish_notation.h"
#include <math.h>
#include <ctype.h>

#define MAX_TOKEN_SIZE 10

// yavlyaetsya li simvol operatorom
int is_operator(char c, char* operators) {
    return strchr(operators, c) != NULL;
}

//  simvol unarnii??(minus"-"xd) 
int is_unary(char c, int index, node* stack_top) {
    return (index == 0 && c == '-') || 
           (c == '-' && stack_top && (stack_top->str[0] == '(' || is_operator(stack_top->str[0], "^cstgql")));
}

// Parsit 4isla ili peremenuiyu
void parse_number_or_variable(char* str, int* i, node** input_node) {
    char token[MAX_TOKEN_SIZE];
    int j = 0;

    if (is_unary(str[*i], *i, *input_node)) {
        token[j++] = str[(*i)++];
    }

    while ((str[*i] >= '0' && str[*i] <= '9') || str[*i] == 'x') {
        token[j++] = str[(*i)++];
    }
    token[j] = '\0';

    push(input_node, token, j);
    (*i)--; // Vernut' indeks nazad, tak kak posledniy raz uvelichilsya zrya
}

// Obarativaet operator
void process_operator(char op, node** counting_stack, node** input_node) {
    char token[2] = {op, '\0'};
    while (*counting_stack && is_operator((*counting_stack)->str[0], "cstgql^*/+-")) {
        push(input_node, pop_next(counting_stack), 1);
    }
    push(counting_stack, token, 1);
}

// Obrabotka funktcii i operatorov
void process_functions_and_operators(char* str, int len, node** counting_stack, node** input_node) {
    for (int i = 0; i < len; i++) {
        if (is_operator(str[i], "cstgql")) {
            char token[2] = {str[i], '\0'};
            push(counting_stack, token, 1);
        } else if (str[i] == '(') {
            char token[2] = {str[i], '\0'};
            push(counting_stack, token, 1);
        } else if (str[i] == ')') {
            while (counting_stack && (*counting_stack)->str[0] != '(') {
                push(input_node, pop_next(counting_stack), 1);
            }
            pop_next(counting_stack); // Udalyayet '('
        } else if (is_operator(str[i], "+-*/^")) {
            process_operator(str[i], counting_stack, input_node);
        } else {
            parse_number_or_variable(str, &i, input_node);
        }
    }
}

// Peredelivaet v pol'skuyu notatsuyu
node* convert_to_polish(char* str, int len) {
    node* counting_stack = NULL;
    node* input_node = NULL;
    init(&counting_stack);
    init(&input_node);

    process_functions_and_operators(str, len, &counting_stack, &input_node);

    while (counting_stack) {
        push(&input_node, pop_next(&counting_stack), 1);
    }
    destroy(&counting_stack);
    return input_node;
}

// Vyzyvaet sootvetstvuyushchiu funktsiyu dlya vypolneniya operatcii
double execute_function(char func, double value) {
    if (func == 's') return sin(value);  // sinus
    if (func == 'c') return cos(value);  // cosinus
    if (func == 't') return tan(value);  // tangens ^.^
    if (func == 'g') return 1 / tan(value);  // kotangentsc
    if (func == 'q') return sqrt(value);  // koren' (ne dereve)
    if (func == 'l') return log(value);  // logarifm
    return 0;
}

// Vyzyvaet sootvetstvuyushchii operatsiyu dlya dvuh operandov
double execute_operation(char op, double a, double b) {
    if (op == '+') return a + b;  // plus
    if (op == '-') return a - b;  // minus
    if (op == '*') return a * b;  // umnozhit'
    if (op == '/') return a / b;  // delit'
    if (op == '^') return pow(a, b);  // stepen'
    return 0;
}

// Vichislenie rezultata po pol'skoi notatcii
double calculate_result(node* input_node, double x) {
    double result = 0;
    stack* counting_stack = NULL;

    while (input_node) {
        char token = input_node->str[0];
        if (token == 'x') {
            push_stack(&counting_stack, x);
        } else if (isdigit(token) || (token == '-' && isdigit(input_node->str[1]))) {
            double number = atof(input_node->str);
            push_stack(&counting_stack, number);
        } else if (is_operator(token, "sctgql")) {
            double value = pop_stack(&counting_stack);
            result = execute_function(token, value);
            push_stack(&counting_stack, result);
        } else {
            double b = pop_stack(&counting_stack);
            double a = pop_stack(&counting_stack);
            result = execute_operation(token, a, b);
            push_stack(&counting_stack, result);
        }
        input_node = input_node->prev;
    }

    result = pop_stack(&counting_stack);
    destroy_stack(&counting_stack);
    return result;
}
