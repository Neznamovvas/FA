#include <stdio.h>
#include <stdlib.h>
#include "1.2.h"

enum {
    SUCCESS,
    ERROR_NUMBER,
    ERROR_MALLOC,
    ERROR_BIG_NUMBER,
};

int main() {
    int T;
    printf("Enter quantity of numbers: ");
    scanf("%d", &T);

    int * input = malloc(sizeof(int) * T);
    int max_number = -1;
    printf("Enter %d numbers: ", T);
    for (int i = 0; i < T; ++i) {
        scanf("%d", &input[i]);
        if (input[i] > max_number) {
            max_number = input[i];
        }
        if (input[i] < 0) {
            printf("Number cant be negative\n");
            return ERROR_NUMBER;
        }
    }

    const int MAX_NUMBER = 1e6;

    if (max_number > MAX_NUMBER) {
        printf("\n");
        return ERROR_BIG_NUMBER;
    }



    int * result = generate_prime_numbers(max_number);
    if (!result) {
        printf("Memory allocation error\n");
        return ERROR_MALLOC;
    }

    for (int i = 0; i < T; ++i) {
        printf("prime number %d corresponds %d\n", input[i], result[input[i] - 1]);
    }
    free(result);
    free(input);

    return SUCCESS;
}