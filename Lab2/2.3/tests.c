#include "2.3.h"
#include "tests.h"

void testing_overfprintf(void) {
    printf("Testing overfprintf:\n");
    
    overfprintf(stdout, "  'ff' from base 16: %to\n", "ff", 16);
    overfprintf(stdout, "  '1010' from base 2: %to\n", "1010", 2);
    overfprintf(stdout, "  '377' from base 8: %to\n", "377", 8);
    overfprintf(stdout, "  '2n9c' from base 36: %to\n", "2n9c", 36);
    overfprintf(stdout, "  '-2a' from base 16: %to\n", "-2a", 16);
    overfprintf(stdout, "  '0' from base 2: %to\n", "0", 2);
    overfprintf(stdout, "  '7f' from base 16: %to\n", "7f", 16);
    overfprintf(stdout, "  %TO (uppercase): %TO\n", "FF", 16, "FF", 16);
    overfprintf(stdout, "  'ff' with base 1: %to\n", "ff", 1);   
    overfprintf(stdout, "  'ff' with base 37: %to\n", "ff", 37);
    
    overfprintf(stdout, "  'hello' from base 10: %to\n", "hello", 10);
    overfprintf(stdout, "  '12g' from base 16: %to\n", "12g", 16);
    overfprintf(stdout, "  '' (empty string): %to\n", "", 16);
    

    overfprintf(stdout, "\nMixed output:\n");
    overfprintf(stdout, "  Number %s (hex) = %to (decimal) = %Ro (roman) = %Zr (zeckendorf)\n", 
                "ff", "ff", 16, 255, 255);

    overfprintf(stdout, "\nReverse conversion check:\n");
    overfprintf(stdout, "  255 = %Cv (hex) = %to (back)\n", 255, 16, "ff", 16);
    
    printf("\nTesting oversprintf:\n");
    char buffer1[100], buffer2[100], buffer3[100];
    
    oversprintf(buffer1, "Binary '1101' = %to", "1101", 2);
    printf("%s\n", buffer1);
    
    oversprintf(buffer2, "Hex 'abc' = %to, octal '77' = %to", "abc", 16, "77", 8);
    printf("%s\n", buffer2);
    
    oversprintf(buffer3, "All formats: %s (hex) = %to = %Ro = %Zr", "1f", "1f", 16, 31, 31);
    printf("%s\n", buffer3);
    
    char buffer4[100], buffer5[100], buffer6[100];
    
    oversprintf(buffer4, "Hex 'ABC' = %TO", "ABC", 16);
    printf("%s\n", buffer4);
    
    oversprintf(buffer5, "Comparison: 'ff' = %to, 'FF' = %TO", "ff", 16, "FF", 16);
    printf("%s\n", buffer5);
    
    oversprintf(buffer6, "Base36 'XYZ' = %TO", "XYZ", 36);
    printf("%s\n", buffer6);


    overfprintf(stdout, "  Number 0: %mi\n", 0);
    overfprintf(stdout, "  Number 1: %mi\n", 1);
    overfprintf(stdout, "  Number 255: %mi\n", 255);
    overfprintf(stdout, "  Number 256: %mi\n", 256);
    overfprintf(stdout, "  Number 65535: %mi\n", 65535);
    overfprintf(stdout, "  Number -1: %mi\n", -1);
    overfprintf(stdout, "  Number -255: %mi\n", -255);
    
    int test_num = 0x12345678;
    overfprintf(stdout, "\nByte order check (0x12345678):\n");
    overfprintf(stdout, "  Memory dump: %mi\n", test_num);
    overfprintf(stdout, "  Expected for little-endian: 01111000 01010110 00110100 00010010\n");
    
    int signed_num = 255;
    unsigned int unsigned_num = 255;
    overfprintf(stdout, "  Number 255:\n");
    overfprintf(stdout, "    signed (%%mi): %mi\n", signed_num);
    overfprintf(stdout, "    unsigned (%%mu): %mu\n", unsigned_num);
    
    signed_num = -1;
    unsigned_num = 4294967295u; 
    overfprintf(stdout, "  Number -1 / 4294967295:\n");
    overfprintf(stdout, "    signed -1 (%%mi): %mi\n", signed_num);
    overfprintf(stdout, "    unsigned 4294967295 (%%mu): %mu\n", unsigned_num);

    overfprintf(stdout, "\nMixed output with %%mi:\n");
    overfprintf(stdout, "  Number %d in memory: %mi\n", 255, 255);
    overfprintf(stdout, "  Number %d in memory: %mi\n", -1, -1);


    overfprintf(stdout, "  Number 0.5: %md\n", 0.5);
    overfprintf(stdout, "  Number 0.25: %md\n", 0.25);
    overfprintf(stdout, "  Number 0.5f: %mf\n", 0.5f);
    overfprintf(stdout, "  Number 0.25f: %mf\n", 0.25f);
    overfprintf(stdout, "  Float 1.0f (%%mf): %mf\n", 1.0f);
    overfprintf(stdout, "  Double 1.0 (%%md): %md\n", 1.0);
}

void testing_oversprintf(void) {
    printf("\nTesting oversprintf:\n");
    char buffer7[100], buffer8[100], buffer9[100];
    
    oversprintf(buffer7, "Memory dump of 255: %mi", 255);
    printf("%s\n", buffer7);
    
    oversprintf(buffer8, "Memory dump of -1: %mi", -1);
    printf("%s\n", buffer8);
    
    oversprintf(buffer9, "Number %d = %mi = %Cv (hex)", 255, 255, 255, 16);
    printf("%s\n", buffer9);
    
    char buffer10[100], buffer11[100], buffer12[100], buffer13[100];
    
    oversprintf(buffer10, "Memory dump of 255: %%mi=%mi, %%mu=%mu", 255, 255u);
    printf("%s\n", buffer10);
    
    oversprintf(buffer11, "Memory dump of -1: %%mi=%mi", -1);
    printf("%s\n", buffer11);
    
    oversprintf(buffer12, "Memory dump of 4294967295: %%mu=%mu", 4294967295u);
    printf("%s\n", buffer12);
    
    oversprintf(buffer13, "Comparison: number %u = %%mu=%mu = %%Cv=%Cv", 
                255u, 255u, 255u, 16);
    printf("%s\n", buffer13);
    
    char buffer14[200], buffer15[200], buffer16[200];
    
    oversprintf(buffer14, "Memory dump of 1.0: %md", 1.0);
    printf("%s\n", buffer14);
    
    oversprintf(buffer15, "Memory dump of pi: %md", 3.1415926535);
    printf("%s\n", buffer15);
    
    oversprintf(buffer16, "Comparison: 1.0 = %md, -1.0 = %md", 1.0, -1.0);
    printf("%s\n", buffer16);

    char buffer17[100], buffer18[100], buffer19[100];
    
    oversprintf(buffer17, "Memory dump of 1.0f: %mf", 1.0f);
    printf("%s\n", buffer17);
    
    oversprintf(buffer18, "Memory dump of 0.1f: %mf", 0.1f);
    printf("%s\n", buffer18);
    
    oversprintf(buffer19, "Comparison: 1.0f = %mf, -1.0f = %mf", 1.0f, -1.0f);
    printf("%s\n", buffer19);
}