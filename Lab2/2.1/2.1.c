#include "2.1.h"
#include <math.h>
#include <stdio.h>

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

void find_best_rational_approximation(double fraction, int max_denominator, 
                                     int *best_numerator, int *best_denominator, 
                                     double *best_error, bool *exact_match) {
    *best_error = 1.0;
    *exact_match = false;
    

    int denominator = 1;
    for (int precision = 0; precision < 12 && denominator <= max_denominator; precision++) {
        double exact_value = fraction * denominator;
        int numerator = (int)round(exact_value);
        double error = fabs(exact_value - numerator);
        
        if (error < *best_error) {
            *best_error = error;
            *best_numerator = numerator;
            *best_denominator = denominator;
        }
        
        if (error < 1e-12) {
            *exact_match = true;
            return;
        }
        
        denominator *= 10;
    }
    

    for (denominator = 1; denominator <= 1000; denominator++) {
        int numerator = (int)round(fraction * denominator);
        double reconstructed = (double)numerator / (double)denominator;
        double error = fabs(fraction - reconstructed);
        
        if (error < *best_error) {
            *best_error = error;
            *best_numerator = numerator;
            *best_denominator = denominator;
            
            if (error < 1e-12) {
                *exact_match = true;
                return;
            }
        }
    }
}

void fraction_analyze(int system, int count, ...) {
    if (count <= 0) {
        printf("Error: Incorrect quantity of fractions\n");
        return;
    }
    
    if (system < 2) {
        printf("Error: Incorrect base number\n");
        return;
    }

    va_list args;
    va_start(args, count);
    
    printf("Analysis of fractions in the base %d number system:\n", system);
    printf("----------------------------------------\n");
    
    int processed_fractions = 0;
    
    for (int i = 0; i < count; i++) {
        double fraction = va_arg(args, double);

        if (fraction <= 0.0 || fraction >= 1.0) {
            printf("Error: Fraction %f is not in range (0;1)\n", fraction);
            continue;
        }
        
        if (isnan(fraction)) {
            printf("Error: Fraction %f is NaN\n", fraction);
            continue;
        }
        
        if (isinf(fraction)) {
            printf("Error: Fraction %f is infinite\n", fraction);
            continue;
        }
        
        int best_numerator, best_denominator;
        double best_error;
        bool exact_match;
        
        find_best_rational_approximation(fraction, 1000000000, 
                                        &best_numerator, &best_denominator, 
                                        &best_error, &exact_match);
        

        int common_divisor = gcd(best_numerator, best_denominator);
        int numerator = best_numerator / common_divisor;
        int denominator = best_denominator / common_divisor;
        

        int temp_denom = denominator;
        bool is_finite = true;
        
        for (int p = 2; p <= temp_denom && is_finite; ++p) {
            if (temp_denom % p == 0) {
                bool base_contains_factor = false;
                int temp_base = system;
                
                while (temp_base % p == 0) {
                    temp_base /= p;
                    base_contains_factor = true;
                }
                
                if (!base_contains_factor) {
                    is_finite = false;
                    break;
                }
                
                while (temp_denom % p == 0) {
                    temp_denom /= p;
                }
            }
        }
        
        if (temp_denom > 1 && is_finite) {
            bool base_contains_factor = false;
            int temp_base = system;
            
            while (temp_base % temp_denom == 0) {
                temp_base /= temp_denom;
                base_contains_factor = true;
            }
            
            if (!base_contains_factor) {
                is_finite = false;
            }
        }
        

        if (exact_match) {
            printf("Fraction %.10f (%d/%d) - %s\n", 
                   fraction, numerator, denominator,
                   is_finite ? "is finite" : "is infinite");
        } else {
            printf("Fraction %.10f (%d/%d) - %s (error: %.2e)\n", 
                   fraction, numerator, denominator,
                   is_finite ? "would be finite" : "is infinite",
                   best_error);
            

            if (!is_finite) {
                if (best_error < 1e-6) {
                    printf("  Note: Periodic fraction with good approximation\n");
                } else {
                    printf("  Note: Poor approximation - likely complex periodic pattern\n");
                }
            }
        }
        
        processed_fractions++;
    }
    
    va_end(args);
    
    if (processed_fractions == 0) {
        printf("No fractions were successfully processed\n");
    } else {
        printf("Successfully processed %d out of %d fractions\n", processed_fractions, count);
    }
    printf("\n");
}


