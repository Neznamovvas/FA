#ifndef _1_7_H
#define _1_7_H
#include <stdio.h>
#include <limits.h>

void print_usage();
int handler_min_cc(char* number, int length);
int convert_min_cc_to_ten_cc(char* number, int length, int min_cc);
int solve(FILE* input, FILE* output);

#endif 