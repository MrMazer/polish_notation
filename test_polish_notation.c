#include "polish_notation.h"
#include "string.h"
#include "parser.h"

int main() {
  
    char expression[] = "sin(x)+ 1";
    int len = strlen(expression);
    format(expression, &len);
    node* polish = convert_to_polish(expression, len);

  node* polish_prev = get_prev(polish);
    double result = calculate_result(polish_prev, 1.57);

    printf("Результат: %lf\n", result);

    destroy(&polish);

    return 0;
}