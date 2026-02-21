#include <stdio.h>
#include <stdlib.h>

#include "1.6.h"

enum {
    SUCCESS,
    ERROR_WRONG_ARGUMENTS,
    ERROR_WRONG_EPSILON,
};


int main(int argc, char * argv[]) {
    if (argc != 2) {
        printf("Enter the measurement accuracy\n");
        printf("usage: 1.6 epsilon\n");
        return ERROR_WRONG_ARGUMENTS;
    }

    int flag = validate_double(argv[1]);
    if (flag == 0) {
        printf("Enter positive real number\n");
        printf("usage 1.6 epsilon\n");
        return ERROR_WRONG_EPSILON;
    }


    double eps = atof(argv[1]);

    double a = 0.0, b = 1.0;
    double b_for_answer_c = 0.99999999;

    double answer_a = solve(function_a, eps, a, b);
    double answer_b = solve(function_b, eps, a, b);
    double answer_c = solve(function_c, eps, a, b_for_answer_c);
    double answer_d = solve(function_d, eps, a, b);
    
    printf("integral ln(1+x)/x is equal to %lf\n", answer_a);
    printf("integral e^(-x^2/2) is equal to %lf\n", answer_b);
    printf("integral ln(1/(1-x)) is equal to %lf\n", answer_c);
    printf("integral x^x is equal to %lf\n", answer_d);

    return 0;
}