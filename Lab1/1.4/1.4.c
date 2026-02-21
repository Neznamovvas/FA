#include "1.4.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>


double factorial(int n) {
    double result = 1.0;
    for (int i = 1; i <= n; ++i) {
        result *= i;
    }

    return result;
}

int * prime_numbers(int count) {
    int * numbers = malloc(sizeof(int) * count);

    for (int i = 0; i < count; ++i) {
        numbers[i] = 0;
    }

    int index = 0;
    for (int i = 2; i < count; ++i) {
        if (numbers[i]) {
            continue;
        }
        for (int j = i + i; j < count; j += i) {
            numbers[j] = 1;
        }
    }
    return numbers;
}

double limit_e_calc(double n) {
    return pow(1 + 1.0/n, n);
}

double limit_e(double e) {
    double n = 0;
    double prev_value = limit_e_calc(n++);
    double result = limit_e_calc(n++);
    while (fabs(result - prev_value) >= e) {
        prev_value = result;
        result = limit_e_calc(n++);
    }
    return result;
}


double series_e_calc(int n) {
    return 1.0/factorial(n);
}


double series_e(double e) {
    int n = 0;
    double prev_value = series_e_calc(n++);
    double result = prev_value + series_e_calc(n++);

    while ( fabs(result - prev_value) >= e) {
        prev_value = result;
        result = prev_value + series_e_calc(n++);
    }   
    return result;
}

double equation_e(double e) {
    double l = 2;
    double r = 4;

    double mid;
    while (fabs(r - l) >= e) {
        mid = (l + r) / 2.0;
        if (log(mid) - 1 > 0) {
            r = mid;
        }
        else {
            l = mid;
        }
    }
    return (l + r)/2.0;
}

double limit_gamma_calc(int m) {
    double summa = 0;
    for (int k = 1; k <= m; ++k) {
        double sochetaniya = (factorial(m))/(factorial(m - k) * factorial(k));

        summa += (sochetaniya * (pow(-1, k)/k)) * log(factorial(k));
    }
    return summa;
}

double limit_gamma(double e) {
    int m = 1;
    double prev_value = limit_gamma_calc(m++);
    double result = limit_gamma_calc(m++);

    while (fabs(result - prev_value) >= e) {
        if (m == 40) {
            break;
        }
        prev_value = result;
        result = limit_gamma_calc(m++);
    }
    return result;
}


double series_gamma_calc(int k) {
    int sqrt_k = sqrt(k);
    return (1.0/(sqrt_k * sqrt_k) - 1.0/k);
}


double series_gamma(double e) {
    int k = 2;
    double prev_prev_value = series_gamma_calc(k++);
    double prev_value = prev_prev_value + series_gamma_calc(k++);
    double result = prev_value + series_gamma_calc(k++);

    while ( fabs(result - prev_value) >= e   || fabs(prev_value - prev_prev_value) >= e) {
        
        prev_prev_value = prev_value;
        prev_value = result;
        result = prev_value + series_gamma_calc(k++);
    }
    return (equation_pi(e) * equation_pi(e))/(-6) + result;
}

double equation_gamma_calc(int t, int *prime_numbers_array) {
    double proisvedenie = 1.0;
    for (int p = 2; p < t; p++) {
        if (prime_numbers_array[p] == 0) {
            proisvedenie *= ((p - 1.0)/ ((double)(p)));
        }
    }
    return log(t) * proisvedenie;
}


double equation_gamma(double e) {
    int t_max = 1e6;
    int * prime_numbers_array = prime_numbers(t_max);
    if (!prime_numbers_array) {
        return -1;
    }

    double result_limit = equation_gamma_calc(t_max, prime_numbers_array);    
    
    double l = 0;
    double r = 1;
    double mid;

    while (fabs(r - l) >= e) {
        mid = (l + r) / 2.0;
        if (exp(-mid) - result_limit > 0) {
            l = mid;
        }
        else {
            r = mid;
        }
    }

    free(prime_numbers_array);
    return (l + r) / 2.0;

}

double limit_ln2_calc(double n) {
    return n * (pow(2, 1 / n) - 1);
}


double limit_ln2(double e) {
    double n = 1;
    double prev_value = limit_ln2_calc(n++);
    double result = limit_ln2_calc(n++);
    while ( fabs(result - prev_value) >= e) {
        prev_value = result;
        result = limit_ln2_calc(n++);
    }
    return result;
}

double series_ln2_calc(double n) {
    return (pow(-1, n - 1)) / n;
}

double series_ln2(double e) {
    double n = 1;
    double prev_value = series_ln2_calc(n++);
    double result = prev_value + series_ln2_calc(n++);
    while ( fabs(result - prev_value) >= e) {
        prev_value = result;
        result = prev_value + series_ln2_calc(n++);
    }
    return result;
}

double equation_ln2(double e) {
    double l = 0;
    double r = 1;
    double mid;

    while (fabs(r - l) >= e) {
        mid = (l + r) / 2.0;
        if (exp(mid) - 2 > 0) {
            r = mid;
        }
        else {
            l = mid;
        }
    }
    return (l + r) / 2.0;
}

double limit_pi_calc(int n) {
    double chislitel = pow( pow(2, n) * factorial(n) , 4);
    double znamenatel = n * pow(factorial(2*n), 2);
    double result = chislitel/znamenatel;
    return result;
}


double limit_pi(double e) {
    int n = 1;
    double prev_value = limit_pi_calc(n++);
    double result = limit_pi_calc(n++);

    int count_iterations = 0;
    while ( fabs(result - prev_value) >= e) {
        prev_value = result;
        result = limit_pi_calc(n++);
        ++count_iterations;
        if (count_iterations == 19) {
            break;
        }
    }
    return result;
}

double series_pi_calc(int n) {
    return (pow(-1, n - 1))/(2.0 * n - 1);
}

double series_pi(double e) {
    int n = 1;
    double prev_value = series_pi_calc(n++);
    double result = prev_value + series_pi_calc(n++);
    while ( fabs(result - prev_value) >= e) {
        prev_value = result;
        result = series_pi_calc(n++) + prev_value;
    }
    return 4 * result;
}

double equation_pi(double e) {
    double value = 3.0;

    while (cos(value) + 1.0  >= e) {
        value -= (cos(value) + 1)/(-sin(value));
    }

    return value;
}

double limit_sqrt2_calc(double x_n) {
    return x_n - (x_n * x_n) / 2 + 1;
}

double limit_sqrt2(double e) {
    double prev_value = -0.5;
    double result = limit_sqrt2_calc(prev_value);
    while ( fabs(result - prev_value) >= e ) {
        prev_value = result;
        result = limit_sqrt2_calc(prev_value);
    }
    return result;
}

double series_sqrt2_calc(double k) {
    return pow(2, pow(2, -k));
}

double series_sqrt2(double e) {
    double k = 2;
    double prev_value = series_sqrt2_calc(k++);
    double result = prev_value * series_sqrt2_calc(k++);
    while (fabs(result - prev_value) >= e) {
        prev_value = result;
        result = prev_value * series_sqrt2_calc(k++);
    }
    return result;
}

double equation_sqrt2(double e) {
    double l = 1;
    double r = 3;

    double mid;
    while (fabs(r - l) >= e) {
        mid = (l + r) / 2.0;
        if (mid * mid - 2 > 0) {
            r = mid;
        }
        else {
            l = mid;
        }
    }
    return (l + r)/2.0;
}