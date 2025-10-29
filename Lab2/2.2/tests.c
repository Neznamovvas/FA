#include "2.2.h"
#include "tests.h"
#include <stdio.h>

void test_memchr(void) {
    printf("1. Testing memchr:\n");
    
    char data[] = "Hello World!";
    
    
    char *result = memchr(data, 'W', 12);
    printf("   Find 'W' in 'Hello World!': %s\n", result ? "FOUND" : "NOT FOUND");
    
    
    result = memchr(data, 'z', 12);
    printf("   Find 'z' in 'Hello World!': %s\n", result ? "FOUND" : "NOT FOUND");
    
    
    result = memchr(NULL, 'a', 5);
    printf("   NULL pointer test: %s\n", result ? "FAIL" : "PASS");
    
    printf("   ---\n");
}

void test_memcmp(void) {
    printf("2. Testing memcmp:\n");
    
    char str1[] = "Hello";
    char str2[] = "Hello";
    char str3[] = "Helln";
    
    
    int result = memcmp(str1, str2, 5);
    printf("   'Hello' vs 'Hello': %d (expected: 0)\n", result);
    
    
    result = memcmp(str1, str3, 5);
    printf("   'Hello' vs 'Helln': %d (expected: >0)\n", result);
    
    
    result = memcmp(NULL, str2, 5);
    printf("   NULL pointer test: %d (expected: -1)\n", result);
    
    printf("   ---\n");
}

void test_memcpy(void) {
    printf("3. Testing memcpy:\n");
    
    char src[] = "Hello World!";
    char dest[20];
    
    
    memcpy(dest, src, 13);
    printf("   Copy 'Hello World!': %s\n", dest);
    
    
    memcpy(dest, src, 5);
    dest[5] = '\0';
    printf("   Copy first 5 chars: %s\n", dest);
    
    
    void *result = memcpy(NULL, src, 5);
    printf("   NULL dest test: %s\n", result == NULL ? "PASS" : "FAIL");
    
    printf("   ---\n");
}

void test_memset(void) {
    printf("4. Testing memset:\n");
    
    char buffer[20] = "Hello World!";
    
    
    memset(buffer, 'X', 5);
    printf("   Set first 5 chars to 'X': %s\n", buffer);
    
    
    memset(buffer, 0, sizeof(buffer));
    printf("   Set to zeros: [");
    for (int i = 0; i < 10; i++) {
        printf("%d", buffer[i]);
        if (i < 9) printf(",");
    }
    printf("]\n");
    
    
    void *result = memset(NULL, 'A', 5);
    printf("   NULL pointer test: %s\n", result == NULL ? "PASS" : "FAIL");
    
    printf("   ---\n");
}

void test_strncat(void) {
    printf("5. Testing strncat:\n");
    
    char dest[50] = "Hello";
    char src[] = " World!";
    
    
    strncat(dest, src, 7);
    printf("   Concatenate ' World!': %s\n", dest);
    
    
    char dest2[50] = "Hello";
    strncat(dest2, src, 3);
    printf("   Concatenate 3 chars: %s\n", dest2);
    
    
    char *result = strncat(NULL, src, 5);
    printf("   NULL dest test: %s\n", result == NULL ? "PASS" : "FAIL");
    
    printf("   ---\n");
}

void test_strchr(void) {
    printf("6. Testing strchr:\n");
    
    char str[] = "Hello World!";
    
    
    char *result = strchr(str, 'W');
    printf("   Find 'W' in 'Hello World!': %s\n", result ? result : "NOT FOUND");
    
    
    result = strchr(str, 'z');
    printf("   Find 'z' in 'Hello World!': %s\n", result ? "FOUND" : "NOT FOUND");
    
    
    result = strchr(str, '\0');
    printf("   Find null terminator: %s\n", result ? "FOUND" : "NOT FOUND");
    
    
    result = strchr(NULL, 'a');
    printf("   NULL pointer test: %s\n", result ? "FAIL" : "PASS");
    
    printf("   ---\n");
}

void test_strncmp(void) {
    printf("7. Testing strncmp:\n");
    
    char str1[] = "Hello";
    char str2[] = "Hello";
    char str3[] = "Helln";
    
    
    int result = strncmp(str1, str2, 5);
    printf("   'Hello' vs 'Hello' (5 chars): %d\n", result);
    
    
    result = strncmp(str1, str3, 5);
    printf("   'Hello' vs 'Helln' (5 chars): %d\n", result);
    
    
    result = strncmp(str1, str3, 4);
    printf("   'Hello' vs 'Helln' (4 chars): %d\n", result);
    
    
    result = strncmp(NULL, str2, 5);
    printf("   NULL pointer test: %d\n", result);
    
    printf("   ---\n");
}

void test_strncpy(void) {
    printf("8. Testing strncpy:\n");
    
    char src[] = "Hello World!";
    char dest[20];
    
    
    strncpy(dest, src, 13);
    printf("   Copy full string: %s\n", dest);
    
    
    char dest2[10];
    strncpy(dest2, src, 5);
    dest2[5] = '\0';
    printf("   Copy 5 chars: %s\n", dest2);
    
    
    char dest3[15];
    strncpy(dest3, src, sizeof(dest3) - 1); 
    dest3[sizeof(dest3) - 1] = '\0'; 
    printf("   Copy with safe padding: %s\n", dest3);
    
    
    char dest4[10];
    strncpy(dest4, "Hello", 8); 
    printf("   Padding behavior: [");
    for (int i = 0; i < 8; i++) {
        if (dest4[i] == '\0') 
            printf("\\0");
        else 
            printf("%c", dest4[i]);
        if (i < 7) printf(" ");
    }
    printf("]\n");
    
    
    char *result = strncpy(NULL, src, 5);
    printf("   NULL dest test: %s\n", result == NULL ? "PASS" : "FAIL");
    
    printf("   ---\n");
}

void test_strcspn(void) {
    printf("9. Testing strcspn:\n");
    
    char str[] = "Hello World!";
    char reject[] = " ,!";
    
    
    size_t len = strcspn(str, reject);
    printf("   Length until [ ,!]: %zu\n", len);
    
    
    len = strcspn(str, "z");
    printf("   Length until 'z': %zu\n", len);
    
    
    len = strcspn(NULL, reject);
    printf("   NULL pointer test: %zu\n", len);
    
    printf("   ---\n");
}

void test_strerror(void) {
    printf("10. Testing strerror:\n");
    
    
    char *error = strerror(0);
    printf("   Error 0: %s\n", error);
    
    error = strerror(2);
    printf("   Error 2: %s\n", error);
    
    
    error = strerror(999);
    printf("   Error 999: %s\n", error);
    
    printf("   ---\n");
}

void test_strlen(void) {
    printf("11. Testing strlen:\n");
    
    char str[] = "Hello World!";
    
    
    size_t len = strlen(str);
    printf("   'Hello World!' length: %zu\n", len);
    
    
    len = strlen("");
    printf("   Empty string length: %zu\n", len);
    
    
    len = strlen(NULL);
    printf("   NULL pointer length: %zu\n", len);
    
    printf("   ---\n");
}

void test_strpbrk(void) {
    printf("12. Testing strpbrk:\n");
    
    char str[] = "Hello World!";
    char accept[] = " ,!";
    
    
    char *result = strpbrk(str, accept);
    printf("   First of [ ,!]: %s\n", result ? result : "NOT FOUND");
    
    
    result = strpbrk(str, "z");
    printf("   First of 'z': %s\n", result ? "FOUND" : "NOT FOUND");
    
    
    result = strpbrk(NULL, accept);
    printf("   NULL pointer test: %s\n", result ? "FAIL" : "PASS");
    
    printf("   ---\n");
}

void test_strrchr(void) {
    printf("13. Testing strrchr:\n");
    
    char str[] = "Hello World! Hello!";
    
    
    char *result = strrchr(str, 'l');
    printf("   Last 'l' position: %ld\n", result - str);
    printf("   String from last 'l': %s\n", result);
    
    
    result = strrchr(str, 'o');
    printf("   Last 'o' position: %ld\n", result - str);
    
    
    result = strrchr(str, 'z');
    printf("   Last 'z': %s\n", result ? "FOUND" : "NOT FOUND");
    
    
    result = strrchr(NULL, 'a');
    printf("   NULL pointer test: %s\n", result ? "FAIL" : "PASS");
    
    printf("   ---\n");
}

void test_strstr(void) {
    printf("14. Testing strstr:\n");
    
    char haystack[] = "Hello World! Welcome to C programming.";
    char needle1[] = "World";
    char needle2[] = "C programming";
    char needle3[] = "nonexistent";
    
    
    char *result = strstr(haystack, needle1);
    printf("   Find 'World': %s\n", result ? result : "NOT FOUND");
    
    
    result = strstr(haystack, needle2);
    printf("   Find 'C programming': %s\n", result ? result : "NOT FOUND");
    
    
    result = strstr(haystack, needle3);
    printf("   Find 'nonexistent': %s\n", result ? "FOUND" : "NOT FOUND");
    
    
    result = strstr(haystack, "");
    printf("   Empty needle: %s\n", result ? "FOUND" : "NOT FOUND");
    
    
    result = strstr(NULL, needle1);
    printf("   NULL pointer test: %s\n", result ? "FAIL" : "PASS");
    
    printf("   ---\n");
}

void test_strtok(void) {
    printf("15. Testing strtok:\n");
    
    char text[] = "apple,banana;orange:grape";
    char copy[50];
    

    
    printf("   Original: %s\n", text);
    printf("   Tokens: ");
    

    char *token = strtok(text, ",;:");
    while (token != NULL) {
        printf("[%s] ", token);
        token = strtok(NULL, ",;:");
    }
    printf("\n");
    

    char text2[] = "   Multiple   spaces   here   ";
    
    printf("   Spaces test: ");
    token = strtok(text2, " ");
    while (token != NULL) {
        printf("[%s] ", token);
        token = strtok(NULL, " ");
    }
    printf("\n");
    

    token = strtok(copy, NULL);
    printf("   NULL delimiter: %s\n", token ? "FAIL" : "PASS");
    
    printf("   ---\n");
}