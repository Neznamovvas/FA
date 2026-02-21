#include "2.1.h"

int main() {

    fraction_analyze(10, 3, 0.5, 0.25, 0.125);
    
    fraction_analyze(10, 4, 1.0/3.0, 2.0/3.0, 1.0/7.0, 1.0/9.0);
    
    fraction_analyze(10, 3, 1.0/3, 0.3333333333, 0.142857142857);
    
    fraction_analyze(3, 2, 0.1, 1.0/3.0);

    fraction_analyze(12, 2, 0.1, 1.0/3.0);

    fraction_analyze(255, 2, 1/255.0, 0.555555555555555555555555);

    
    return 0;

}