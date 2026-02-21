#ifndef _1_4_H
#define _1_4_H


double factorial(int n);
int * prime_numbers(int count);

double limit_e_calc(double n);
double series_e_calc(int n);
double limit_e(double e);
double series_e(double e);
double equation_e(double e);

double limit_gamma_calc(int m);
double series_gamma_calc(int k);
double equation_gamma_calc(int t, int *prime_numbers_array);
double limit_gamma(double e);
double series_gamma(double e);
double equation_gamma(double e);

double limit_ln2_calc(double n);
double series_ln2_calc(double n);
double limit_ln2(double e);
double series_ln2(double e);
double equation_ln2(double e);

double limit_pi_calc(int n);
double series_pi_calc(int n);
double limit_pi(double e);
double series_pi(double e);
double equation_pi(double e);

double limit_sqrt2_calc(double x_n);
double series_sqrt2_calc(double k);
double limit_sqrt2(double e);
double series_sqrt2(double e);
double equation_sqrt2(double e);

#endif