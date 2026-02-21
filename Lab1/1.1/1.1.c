#include "1.1.h"
#include <stdio.h>

void print_usage() {
    printf("1.1. [number] [flag]\n\n");
    printf("flags and arguments: \n");
    printf("flag -h or /h: natural numbers up to 100 that are multiples of number\n");
    printf("flag -p or /p: determine if a number is prime\n");
    printf("flag -s or /s: into hex system\n");
    printf("flag -e or /e: table of powers. X <= 10\n");
    printf("flag -a or /a: calculate sum 1 + ... + x\n");
    printf("flag -f or /f: calculate factorial x >= 0\n");
}


int h_flag(int* result, const int number) {
    int index = 0;
    for (int i = 1; i <= 100; ++i) {
        if (i % number == 0) {
            result[index++] = i;
        }
    }
    return index;
}


int p_flag(const int number) {
    for (int i = 2; i * i <= number; ++i) {
        if (number % i == 0) {
            return 0;
        }
    }
    return 1;
}


int s_flag(char* result, const int number) {
    int copy_number = number;

    int index = 32;

    int r;
    while (copy_number != 0) {
        r = copy_number % 16;
        if (r > 9) {
            result[index] = (r - 10) + 'A';
        }
        else {
            result[index] = r + '0'; 
        }
        index--;
        copy_number /= 16;
    }    
    return ++index;
}


void e_flag(long long** result, const int number) {
    long long temp;
    for (long long i = 0; i < 10; ++i) {
        temp = 1;
        for (int j = 0; j < number; ++j) {
            temp *= (i + 1);
            result[i][j] = temp;
        }
    }
}


long long a_flag(const int number) {
    long long result = 0;
    for (int i = 1; i <= number; ++i) {
        result += i;
    }
    return result;
}

long long f_flag(const int number) {
    if (number <= 1) {
        return number;
    }
    long long result = 1;
    for (long long i = 2; i <= number; ++i) {
        result *= i;
    }
    return result;    
}

int str_to_int(char * number) {
    int res = 0;
    char *p = number;

    int flag = 1;

    if (*p == '-') {
        flag *= -1;
        p++;
    }

    while (*p != 0) {
        res = res * 10 + (*p - '0');
        p++;
    }

    return res * flag;
}