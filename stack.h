#ifndef SRC_STACK_H_
#define SRC_STACK_H_

#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    char str[10];
    struct node* next;
    struct node* prev;
} node;

typedef struct stack {
    double num;
    struct stack* next;
} stack;

void init(node** head);
void push(node** head, char *str, int len);
char* pop_next(node** head);
char* pop_prev(node** head);
void destroy(node** head);
node* get_prev(node* node);
double pop_stack(stack** head);
void push_stack(stack** head, double num);
void destroy_stack(stack** head);

#endif  // SRC_STACK_H_