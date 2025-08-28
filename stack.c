#include <stdlib.h>
#include "stack.h"
#include <string.h>

void init(node** head) {
    *head =  NULL;
}

void push(node** head, char* str, int len) {
    node* tmp = (node*)malloc(sizeof(node));
    for (int i = 0; i < len; i++) {
        tmp->str[i] = str[i];
    }
    tmp->str[len] = '\0';
    tmp->next = (*head);
    tmp->prev = NULL;
    if (*head != NULL) (*head)->prev = tmp;
    (*head) = tmp;
}

char* pop_next(node** head) {
    static char str[10];
    if (*head == NULL) {
        return NULL;
    } else {
        node* tmp;
        tmp = *head;
        strcpy(str, (*head)->str);
        *head = (*head)->next;
        free(tmp);
    }
    return str;
}

void destroy(node** head) {
    node* tmp = NULL;
    if (head != NULL) {
    while (*head != NULL) {
        tmp = *head;
        *head = (*head)->next;
        free(tmp);
    }
    }
}
void destroy_stack(stack** head) {
    stack* tmp = NULL;
    if (head != NULL) {
    while (*head != NULL) {
        tmp = *head;
        *head = (*head)->next;
        free(tmp);
    }
    }
}

node* get_prev(node* node) {
    while (node->next != NULL) {
        node = node->next;
    }
    return node;
}

void push_stack(stack** head, double num) {
    stack* tmp = (stack*)malloc(sizeof(stack));
    tmp->num = num;
    tmp->next = (*head);
    (*head) = tmp;
}

double pop_stack(stack** head) {
    double num;
    if (*head == NULL) {
        return 0;
    } else {
        stack* tmp;
        tmp = *head;
        num = tmp->num;
        *head = (*head)->next;
        free(tmp);
    }
    return num;
}