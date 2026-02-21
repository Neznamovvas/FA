#include "1.3.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <stddef.h>


void print_usage() {
    char * usage = "1.3 [flag] [arguments]";
    char * flagQ = "-q, /q";
    char * flagM = "-m, /m";
    char * flagT = "-t, /t";
    char * descriptionQ = "arguments: four float numbers";
    char * descriptionM = "arguments: two int numbers";
    char * descriptionT = "arguments: four float numbers";
    printf("%s\n\n", usage);
    printf("flags and arguments: \n");

    printf("%s %20s\n", flagQ, descriptionQ);
    printf("%s %20s\n", flagM, descriptionM);
    printf("%s %20s\n", flagT, descriptionT);
}


void print_quadratic_equation(double* result, int precision, double a, double b, double c) {
    printf("Equation: (%.*f)x^2 + (%.*f)x + (%.*f) = 0\n", precision, a, precision, b, precision, c);
    if (isnan(result[0])) {
        printf("There are no roots in the real numbers\n\n");
    }
    else if (isinf(result[0])) {
        printf("There equation has an infinite number of roots\n\n");
    }
    else {
        printf("Roots : x1 = %.*f, x2 = %.*f\n\n", precision, result[0], precision, result[1]);
    }
}

int check_double_number(char * str) {
    char * ptr = str;

    if (*ptr == '-') {
        ptr++;
        if (*ptr == 0) {
            return 0;
        }
    } 

    if (*ptr == '.') {
        return 0;
    }

    int flag_comma = 0;
    while (*ptr != 0) {
        if (*ptr == '.') {
            if (flag_comma) {
                return 0;
            }
            flag_comma = 1;
        }

        if ( !(*ptr >= '0' && *ptr <= '9') && *ptr != '.') {
            return 0;
        }
        ptr++;
    }

    if (*(--ptr) == '.') {
        return 0; 
    }

    return 1; 
}


int check_int_number(char * str) {
    char * ptr = str;

    if (*ptr == '-') {
        ptr++;
        if (*ptr == 0) {
            return 0;
        }
    }

    int length = 0;
    while (*ptr != 0) {
        if (! (*ptr >= '0' && *ptr <= '9')) {
            return 0;
        }
        length++;
        ptr++;
    }
    return length <= 10;
}

double* solve_quadratic_equation(double e, double a, double b, double c) {
    double * result = malloc(sizeof(double) * 2);

    if (fabs(a) < e) {
        if (fabs(b) < e) {
            if (fabs(c) < e) {
                result[0] = 1.0/0.0; 
                result[1] = 1.0/0.0; 
            }
            else {
                result[0] = NAN;
                result[1] = NAN;
            }
        }
        else {
            double x = -c/b;
            result[0] = x;
            result[1] = x;
        }

        return result;
    }

    double d = b * b - 4 * a * c;
    if (d < 0) {
        result[0] = NAN;
        result[1] = NAN;
    }

    else if (fabs(d) < e) {
        double x = -b/(2 * a);
        result[0] = x;
        result[1] = x;
    }

    else {
        double sqrt_d = sqrt(d);
        double x1 = (-b + sqrt_d) / (2 * a);
        double x2 = (-b - sqrt_d) / (2 * a);

        if (x2 > x1) {
            double temp = x1;
            x1 = x2;
            x2 = temp;
        }

        result[0] = x1;
        result[1] = x2;
    }

    return result;
}

int check_right_triangle(double e, double a, double b, double c) {
    double max_number;
    double other_num_1, other_num_2;
    if ( (c - a) >= e && (c - b) >= e) {
        max_number = c;
        other_num_1 = a;
        other_num_2 = b;
    }

    else if ( (b - a) >= e && (b - c) >= e) {
        max_number = b;
        other_num_1 = a;
        other_num_2 = c;
    }

    else {
        max_number = a;
        other_num_1 = b;
        other_num_2 = c;
    }

    return ( fabs(other_num_1 * other_num_1 + other_num_2 * other_num_2 - max_number * max_number) < e );
}
