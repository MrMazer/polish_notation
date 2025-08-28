#include "parser.h"
#include <stdlib.h>
#include <stdio.h>
/*
c -> cos 
s -> sin
t -> tg
g -> ctg
q -> sqrt
l -> ln
*/

int input(char** strIn, int* len) {
    char* str, *temp;
    int exit_status;

    *len = -1; exit_status = 1;
    temp = (char*) malloc(200 * sizeof(char));
    if (temp == NULL){
        exit_status = 0;
    } else {
        str = temp;
    while (str[(*len)++] != '\n' && exit_status) {
        str[*len] = getchar();
        if (validation(str[*len])) {
            exit_status = 0;
        }
    }
    str[--(*len)] = '\0';
    *strIn = str;
    }
    return exit_status;
}

int validation(char c) {
    return ((c >= 40 && c <=57) || (c >=97 && c<= 122) || c == '^' || c =='\n' || c == ' ') ? 0: 1;
}

void shift(char* str, int* len, int index, int step) {
    for (int i = index; i < *len - step; i++) {
        str[i] = str[i + step];
    }
    *len -= step;
}

int sinCheck(char* str, int* len, int index) {
    int exit_status = 1;
    if (str[index + 1] != 'i' || str[index + 2] != 'n') {
        exit_status = 0;
    } else {
        shift(str, len, index + 1, 2);
        str[index] = 's';
    }
    return exit_status;
}

int cosCheck(char* str, int* len, int index) {
    int exit_status = 1;
    if (str[index + 1] != 'o' || str[index + 2] != 's') {
        exit_status = 0;
    } else {
        shift(str, len, index + 1, 2);
        str[index] = 'c';
    }
    return exit_status;
}

int lnCheck(char* str, int* len, int index) {
    int exit_status = 1;
    if (str[index + 1] != 'n') {
        exit_status = 0;
    } else {
        shift(str, len, index + 1, 1);
        str[index] = 'l';
    }
    return exit_status;
}

int tgCheck(char* str, int* len, int index) {
    int exit_status = 1;
    if (str[index + 1] != 'g') {
        exit_status = 0;
    } else {
        shift(str, len, index + 1, 1);
        str[index] = 't';
    }
    return exit_status;
}

int ctgCheck(char* str, int* len, int index) {
    int exit_status = 1;
    if (str[index + 1] != 't' || str[index + 2] != 'g') {
        exit_status = 0;
    } else {
        shift(str, len, index + 1, 2);
        str[index] = 'g';
    }
    return exit_status;
}

int sqrtCheck(char* str, int* len, int index) {
    int exit_status = 1;
    if (str[index + 1] != 'q' || str[index + 2] != 'r' || str[index + 3] != 't') {
        exit_status = 0;
    } else {
        shift(str, len, index + 1, 3);
        str[index] = 'q';
    }
    return exit_status;
}

int format(char* str, int* len) {
    int exit_status, operatorFlag, operandFlag, bracketCount1, bracketCount2;

    exit_status = 1, operatorFlag = 0, operandFlag = 0, bracketCount1 = 0, bracketCount2 = 0;
    for (int i = 0; i < *len && exit_status; i++) {
        exit_status = 0;
        if (str[i] == '*' || str[i] == '/' || str[i] == '+' || str[i] == '-' || str[i] == '^') {
            if (str[i] != '-') {
                exit_status = (operatorFlag == 1) ? 0 : 1;
            } else {
                exit_status  = 1;
            }
            operandFlag = 0;
        }
        if (str[i] == 'x') {
            operandFlag = 1;
            operatorFlag = 0;
            exit_status += 1;
        }
        if (str[i] == '(') {
            bracketCount1++;
            exit_status += 1;
        }
        if (str[i] == ')') {
            bracketCount2++;
            exit_status += 1;
        }
        if (str[i] >= '0' && str[i] <= '9') {
            operatorFlag = 0;
            operandFlag = 1;
            exit_status += 1;
        }
        if (str[i] == ' ') {
            exit_status += 1;
            shift(str, len, i, 1);
            i--;
        }
        if (str[i] == 's') {
            exit_status += sinCheck(str, len, i);
            exit_status += sqrtCheck(str, len, i);
            if (exit_status != 0) {
                operatorFlag = 1;
                exit_status = (operandFlag == 1) ? 0 : 1;
            }
            }
        if (str[i] == 'c') {
            exit_status += cosCheck(str, len, i);
            exit_status += ctgCheck(str, len, i);
            if (exit_status != 0) {
                operatorFlag = 1;
                exit_status = (operandFlag == 1) ? 0 : 1;
            }
            }
        if (str[i] == 'l') {
            exit_status += lnCheck(str, len, i);
            if (exit_status != 0) {
                operatorFlag = 1;
                exit_status = (operandFlag == 1) ? 0 : 1;
            }
            }
        if (str[i] == 't') {
            exit_status += tgCheck(str, len, i);
            if (exit_status != 0) {
                operatorFlag = 1;
                exit_status = (operandFlag == 1) ? 0 : 1;
            }
            }
    }
    str[*len] = '\0';
    if (bracketCount1 != bracketCount2 || operatorFlag == 1) exit_status = 0;
    return exit_status;
}