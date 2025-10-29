#include "2.3.h"
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <ctype.h>

char* int_to_roman(int num) {
    if (num <= 0 || num > 3999) {
        char* result = malloc(1);
        result[0] = '\0';
        return result;
    }
    
    int values[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
    char* symbols[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};
    

    char* result = malloc(16 * sizeof(char));
    result[0] = '\0';
    
    for (int i = 0; i < 13; i++) {
        while (num >= values[i]) {
            strcat(result, symbols[i]);
            num -= values[i];
        }
    }
    
    return result;
}

void generate_fibonacci(unsigned int limit, unsigned int* fib, int* count) {
    if (limit == 0) {
        *count = 0;
        return;
    }
    
    fib[0] = 1;
    fib[1] = 2;
    *count = 2;
    
    while (1) {
        unsigned int next = fib[*count - 1] + fib[*count - 2];
        if (next > limit) break;
        fib[*count] = next;
        (*count)++;
    }
}


char* int_to_zeckendorf(unsigned int num) {
    if (num == 0) {
        char* result = malloc(2);
        strcpy(result, "0");
        return result;
    }
    
    
    unsigned int fib[100]; 
    int fib_count;
    generate_fibonacci(num, fib, &fib_count);
    
    
    char* result = malloc(fib_count + 2); 
    int result_index = 0;
    
    
    int* representation = calloc(fib_count, sizeof(int));
    
    unsigned int remaining = num;
    for (int i = fib_count - 1; i >= 0; i--) {
        if (fib[i] <= remaining) {
            representation[i] = 1;
            remaining -= fib[i];
        }
    }
    
    
    for (int i = 0; i < fib_count; i++) {
        result[result_index++] = representation[i] ? '1' : '0';
    }
    
    
    result[result_index++] = '1';
    result[result_index] = '\0';
    
    free(representation);
    return result;
}

char* int_to_base_lower(int num, int base) {
    
    if (base < 2 || base > 36) {
        base = 10;
    }
    
    
    if (num == 0) {
        char* result = malloc(2);
        result[0] = '0';
        result[1] = '\0';
        return result;
    }
    
    
    int is_negative = 0;
    unsigned int n;
    if (num < 0) {
        is_negative = 1;
        n = (unsigned int)(-num);
    } else {
        n = (unsigned int)num;
    }
    
    
    int max_len = 32 + 1; 
    char* result = malloc(max_len);
    int index = 0;
    
    
    char digits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    
    
    char temp[32];
    int temp_index = 0;
    
    while (n > 0) {
        temp[temp_index++] = digits[n % base];
        n /= base;
    }
    
    
    if (is_negative) {
        result[index++] = '-';
    }
    
    
    for (int i = temp_index - 1; i >= 0; i--) {
        result[index++] = temp[i];
    }
    
    result[index] = '\0';
    return result;
}


char* int_to_base_upper(int num, int base) {
    
    if (base < 2 || base > 36) {
        base = 10;
    }
    
    
    if (num == 0) {
        char* result = malloc(2);
        result[0] = '0';
        result[1] = '\0';
        return result;
    }
    
    
    int is_negative = 0;
    unsigned int n;
    if (num < 0) {
        is_negative = 1;
        n = (unsigned int)(-num);
    } else {
        n = (unsigned int)num;
    }
    
    
    int max_len = 32 + 1; 
    char* result = malloc(max_len);
    int index = 0;
    
    
    char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
    
    char temp[32];
    int temp_index = 0;
    
    while (n > 0) {
        temp[temp_index++] = digits[n % base];
        n /= base;
    }
    
    
    if (is_negative) {
        result[index++] = '-';
    }
    
    
    for (int i = temp_index - 1; i >= 0; i--) {
        result[index++] = temp[i];
    }
    
    result[index] = '\0';
    return result;
}

char* str_to_decimal_lower(const char* str, int base) {
    
    if (base < 2 || base > 36) {
        base = 10;
    }
    
    
    if (str == NULL || *str == '\0') {
        char* result = malloc(2);
        strcpy(result, "0");
        return result;
    }
    
    
    int is_negative = 0;
    const char* p = str;
    
    if (*p == '-') {
        is_negative = 1;
        p++;
    } else if (*p == '+') {
        p++;
    }
    
    
    while (*p == '0') {
        p++;
    }
    
    
    if (*p == '\0') {
        char* result = malloc(2);
        strcpy(result, "0");
        return result;
    }
    
    
    long long result_num = 0;
    int valid_digits = 0;
    
    while (*p != '\0') {
        char c = *p;
        int digit;
        
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'a' && c <= 'z') {
            digit = c - 'a' + 10;
        } else if (c >= 'A' && c <= 'Z') {
            
            digit = tolower(c) - 'a' + 10;
        } else {
            
            break;
        }
        
        
        if (digit >= base) {
            break;
        }
        
        
        if (result_num > (LLONG_MAX - digit) / base) {
            
            result_num = LLONG_MAX;
            break;
        }
        
        result_num = result_num * base + digit;
        valid_digits++;
        p++;
    }
    
    
    if (valid_digits == 0) {
        char* result = malloc(2);
        strcpy(result, "0");
        return result;
    }
    
    
    if (is_negative) {
        result_num = -result_num;
    }
    
    
    char* result = malloc(32);
    if (result_num == 0) {
        strcpy(result, "0");
    } else {
        sprintf(result, "%lld", result_num);
    }
    
    return result;
}

char* str_to_decimal_upper(const char* str, int base) {
    
    if (base < 2 || base > 36) {
        base = 10;
    }
    
    
    if (str == NULL || *str == '\0') {
        char* result = malloc(2);
        if (result) strcpy(result, "0");
        return result;
    }
    
    
    int is_negative = 0;
    const char* p = str;
    
    if (*p == '-') {
        is_negative = 1;
        p++;
    } else if (*p == '+') {
        p++;
    }
    
    
    while (*p == '0') {
        p++;
    }
    
    
    if (*p == '\0') {
        char* result = malloc(2);
        if (result) strcpy(result, "0");
        return result;
    }
    
    
    long long result_num = 0;
    int valid_digits = 0;
    
    while (*p != '\0') {
        char c = *p;
        int digit;
        
        
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'A' && c <= 'Z') {
            digit = c - 'A' + 10;
        } else {
            
            break;
        }
        
        
        if (digit >= base) {
            break;
        }
        
        
        if (result_num > (LLONG_MAX - digit) / base) {
            
            result_num = LLONG_MAX;
            break;
        }
        
        result_num = result_num * base + digit;
        valid_digits++;
        p++;
    }
    
    
    if (valid_digits == 0) {
        char* result = malloc(2);
        if (result) strcpy(result, "0");
        return result;
    }
    
    
    if (is_negative) {
        result_num = -result_num;
    }
    
    
    char* result = malloc(32);
    if (result) {
        if (result_num == 0) {
            strcpy(result, "0");
        } else {
            sprintf(result, "%lld", result_num);
        }
    }
    
    return result;
}

char* byte_to_binary_string(unsigned char byte) {
    char* result = malloc(9); 
    if (!result) return NULL;
    
    for (int i = 7; i >= 0; i--) {
        result[7 - i] = (byte & (1 << i)) ? '1' : '0';
    }
    result[8] = '\0';
    
    return result;
}


char* int_to_memory_dump(int num) {
    
    unsigned char* bytes = (unsigned char*)&num;
    
    
    
    
    
    char* result = malloc(8 * 4 + 3 + 1);
    if (!result) return NULL;
    
    result[0] = '\0';
    
    for (int i = 0; i < 4; i++) {
        char* byte_str = byte_to_binary_string(bytes[i]);
        if (!byte_str) {
            free(result);
            return NULL;
        }
        
        strcat(result, byte_str);
        free(byte_str);
        
        
        if (i < 3) {
            strcat(result, " ");
        }
    }
    
    return result;
}

char* uint_to_memory_dump(unsigned int num) {
    
    unsigned char* bytes = (unsigned char*)&num;
    
    
    char* result = malloc(8 * 4 + 3 + 1);
    if (!result) return NULL;
    
    result[0] = '\0';
    
    for (int i = 0; i < 4; i++) {
        char* byte_str = byte_to_binary_string(bytes[i]);
        if (!byte_str) {
            free(result);
            return NULL;
        }
        
        strcat(result, byte_str);
        free(byte_str);
        
        
        if (i < 3) {
            strcat(result, " ");
        }
    }
    
    return result;
}

char* double_to_memory_dump(double num) {
    
    unsigned char* bytes = (unsigned char*)&num;
    
    
    char* result = malloc(8 * 8 + 7 + 1);
    if (!result) return NULL;
    
    result[0] = '\0';
    
    for (int i = 0; i < 8; i++) {
        char* byte_str = byte_to_binary_string(bytes[i]);
        if (!byte_str) {
            free(result);
            return NULL;
        }
        
        strcat(result, byte_str);
        free(byte_str);
        
        
        if (i < 7) {
            strcat(result, " ");
        }
    }
    
    return result;
}

char* float_to_memory_dump(float num) {
    
    unsigned char* bytes = (unsigned char*)&num;
    
    
    char* result = malloc(8 * 4 + 3 + 1);
    if (!result) return NULL;
    
    result[0] = '\0';
    
    for (int i = 0; i < 4; i++) {
        char* byte_str = byte_to_binary_string(bytes[i]);
        if (!byte_str) {
            free(result);
            return NULL;
        }
        
        strcat(result, byte_str);
        free(byte_str);
        
        
        if (i < 3) {
            strcat(result, " ");
        }
    }
    
    return result;
}

int overfprintf(FILE* stream, const char* format, ...) {

    if(stream == NULL || format == NULL)
        return 0;
    va_list args;
    va_start(args, format);
    
    int result = 0;
    const char* p = format;
    
    while (*p) {
        if (*p != '%') {
            fputc(*p, stream);
            result++;
            p++;
            continue;
        }
        
        
        p++; 
        
        if (*p == 'R') {
            p++; 
            
            if (*p == 'o') {
                
                int num = va_arg(args, int);
                char* roman = int_to_roman(num);
                if (roman) {
                    fputs(roman, stream);
                    result += strlen(roman);
                    free(roman);
                }
                p++;
            } else {
                
                fputc('%', stream);
                fputc('R', stream);
                result += 2;
            }
        } else if (*p == 'Z') {
            p++; 
            
            if (*p == 'r') {
                
                unsigned int num = va_arg(args, unsigned int);
                char* zeck = int_to_zeckendorf(num);
                if (zeck) {
                    fputs(zeck, stream);
                    result += strlen(zeck);
                    free(zeck);
                }
                p++;
            } else {
                
                fputc('%', stream);
                fputc('Z', stream);
                result += 2;
            }
        } else if (*p == 'C') {
            p++; 
            
            if (*p == 'v') {
                
                int num = va_arg(args, int);
                int base = va_arg(args, int);
                char* base_str = int_to_base_lower(num, base);
                if (base_str) {
                    fputs(base_str, stream);
                    result += strlen(base_str);
                    free(base_str);
                }
                p++;
            } else if (*p == 'V') {
                
                int num = va_arg(args, int);
                int base = va_arg(args, int);
                char* base_str = int_to_base_upper(num, base);
                if (base_str) {
                    fputs(base_str, stream);
                    result += strlen(base_str);
                    free(base_str);
                }
                p++;
            } else {
                
                fputc('%', stream);
                fputc('C', stream);
                result += 2;
            }
        } else if (*p == 't') {
            p++; 
            
            if (*p == 'o') {
                
                char* str = va_arg(args, char*);
                int base = va_arg(args, int);
                char* decimal_str = str_to_decimal_lower(str, base);
                if (decimal_str) {
                    fputs(decimal_str, stream);
                    result += strlen(decimal_str);
                    free(decimal_str);
                }
                p++;
            } else {
                
                fputc('%', stream);
                fputc('t', stream);
                result += 2;
            }
        } else if (*p == 'T') {
            p++; 
            
            if (*p == 'O') {
                
                char* str = va_arg(args, char*);
                int base = va_arg(args, int);
                char* decimal_str = str_to_decimal_upper(str, base);
                if (decimal_str) {
                    fputs(decimal_str, stream);
                    result += strlen(decimal_str);
                    free(decimal_str);
                }
                p++;
            } else {
                
                fputc('%', stream);
                fputc('T', stream);
                result += 2;
            }
        } else if (*p == 'm') {
            p++; 
            
            if (*p == 'i') {
                
                int num = va_arg(args, int);
                char* dump = int_to_memory_dump(num);
                if (dump) {
                    fputs(dump, stream);
                    result += strlen(dump);
                    free(dump);
                }
                p++;
            } else if (*p == 'u') {
                
                unsigned int num = va_arg(args, unsigned int);
                char* dump = uint_to_memory_dump(num);
                if (dump) {
                    fputs(dump, stream);
                    result += strlen(dump);
                    free(dump);
                }
                p++;
            } else if (*p == 'd') {
                
                double num = va_arg(args, double);
                char* dump = double_to_memory_dump(num);
                if (dump) {
                    fputs(dump, stream);
                    result += strlen(dump);
                    free(dump);
                }
                p++;
            } else if (*p == 'f') {
                
                float num = (float)va_arg(args, double); 
                char* dump = float_to_memory_dump(num);
                if (dump) {
                    fputs(dump, stream);
                    result += strlen(dump);
                    free(dump);
                }
                p++;
            } else {
                
                fputc('%', stream);
                fputc('m', stream);
                result += 2;
            }
        } else {
            
            if (*p == 'd' || *p == 'i') {
                int num = va_arg(args, int);
                char buffer[32];
                int len = sprintf(buffer, "%d", num);
                fputs(buffer, stream);
                result += len;
                p++;
            } else if (*p == 'u') {
                unsigned int num = va_arg(args, unsigned int);
                char buffer[32];
                int len = sprintf(buffer, "%u", num);
                fputs(buffer, stream);
                result += len;
                p++;
            } else if (*p == 's') {
                char* str = va_arg(args, char*);
                fputs(str, stream);
                result += strlen(str);
                p++;
            } else if (*p == 'c') {
                char ch = (char)va_arg(args, int);
                fputc(ch, stream);
                result++;
                p++;
            } else if (*p == 'f') {
                double num = va_arg(args, double);
                char buffer[64];
                int len = sprintf(buffer, "%f", num);
                fputs(buffer, stream);
                result += len;
                p++;
            } else if (*p == 'x') {
                unsigned int num = va_arg(args, unsigned int);
                char buffer[32];
                int len = sprintf(buffer, "%x", num);
                fputs(buffer, stream);
                result += len;
                p++;
            } else if (*p == 'X') {
                unsigned int num = va_arg(args, unsigned int);
                char buffer[32];
                int len = sprintf(buffer, "%X", num);
                fputs(buffer, stream);
                result += len;
                p++;
            } else if (*p == 'o') {
                unsigned int num = va_arg(args, unsigned int);
                char buffer[32];
                int len = sprintf(buffer, "%o", num);
                fputs(buffer, stream);
                result += len;
                p++;
            } else {
                
                fputc('%', stream);
                fputc(*p, stream);
                result += 2;
                p++;
            }
        }
    }
    
    va_end(args);
    return result;
}

int oversprintf(char* str, const char* format, ...) {
    
    if(str == NULL || format == NULL)
        return 0;
    va_list args;
    va_start(args, format);
    
    int result = 0;
    const char* p = format;
    char* dest = str;
    
    while (*p) {
        if (*p != '%') {
            *dest = *p;
            dest++;
            result++;
            p++;
            continue;
        }
        
        
        p++; 
        
        if (*p == 'R') {
            p++; 
            
            if (*p == 'o') {
                
                int num = va_arg(args, int);
                char* roman = int_to_roman(num);
                strcpy(dest, roman);
                dest += strlen(roman);
                result += strlen(roman);
                free(roman);
                p++;
            } else {
                
                *dest = '%'; dest++;
                *dest = 'R'; dest++;
                result += 2;
            }
        } else if (*p == 'Z') {
            p++; 
            
            if (*p == 'r') {
                
                unsigned int num = va_arg(args, unsigned int);
                char* zeck = int_to_zeckendorf(num);
                strcpy(dest, zeck);
                dest += strlen(zeck);
                result += strlen(zeck);
                free(zeck);
                p++;
            } else {
                
                *dest = '%'; dest++;
                *dest = 'Z'; dest++;
                result += 2;
            }
        } else if (*p == 'C') {
            p++; 
            
            if (*p == 'v') {
                
                int num = va_arg(args, int);
                int base = va_arg(args, int);
                char* base_str = int_to_base_lower(num, base);
                strcpy(dest, base_str);
                dest += strlen(base_str);
                result += strlen(base_str);
                free(base_str);
                p++;
            } else if (*p == 'V') {
                
                int num = va_arg(args, int);
                int base = va_arg(args, int);
                char* base_str = int_to_base_upper(num, base);
                strcpy(dest, base_str);
                dest += strlen(base_str);
                result += strlen(base_str);
                free(base_str);
                p++;
            } else {
                
                *dest = '%'; dest++;
                *dest = 'C'; dest++;
                result += 2;
            }
        } else if (*p == 't') {
            p++; 
            
            if (*p == 'o') {
                
                char* str_val = va_arg(args, char*);
                int base = va_arg(args, int);
                char* decimal_str = str_to_decimal_lower(str_val, base);
                strcpy(dest, decimal_str);
                dest += strlen(decimal_str);
                result += strlen(decimal_str);
                free(decimal_str);
                p++;
            } else {
                
                *dest = '%'; dest++;
                *dest = 't'; dest++;
                result += 2;
            }
        } else if (*p == 'T') {
            p++; 
            
            if (*p == 'O') {
                
                char* str_val = va_arg(args, char*);
                int base = va_arg(args, int);
                char* decimal_str = str_to_decimal_upper(str_val, base);
                if (decimal_str) {
                    strcpy(dest, decimal_str);
                    dest += strlen(decimal_str);
                    result += strlen(decimal_str);
                    free(decimal_str);
                }
                p++;
            } else {
                
                *dest = '%'; dest++;
                *dest = 'T'; dest++;
                result += 2;
            }
        } else if (*p == 'm') {
            p++; 
            if (*p == 'i') {
                
                int num = va_arg(args, int);
                char* dump = int_to_memory_dump(num);
                if (dump) {
                    strcpy(dest, dump);
                    dest += strlen(dump);
                    result += strlen(dump);
                    free(dump);
                }
                p++;
            } else if (*p == 'u') {
                
                unsigned int num = va_arg(args, unsigned int);
                char* dump = uint_to_memory_dump(num);
                if (dump) {
                    strcpy(dest, dump);
                    dest += strlen(dump);
                    result += strlen(dump);
                    free(dump);
                }
                p++;
            } else if (*p == 'd') {
                
                double num = va_arg(args, double);
                char* dump = double_to_memory_dump(num);
                if (dump) {
                    strcpy(dest, dump);
                    dest += strlen(dump);
                    result += strlen(dump);
                    free(dump);
                }
                p++;
            } else if (*p == 'f') {
                
                float num = (float)va_arg(args, double); 
                char* dump = float_to_memory_dump(num);
                if (dump) {
                    strcpy(dest, dump);
                    dest += strlen(dump);
                    result += strlen(dump);
                    free(dump);
                }
                p++;
            } else {
                
                *dest = '%'; dest++;
                *dest = 'm'; dest++;
                result += 2;
            }
        } else {
            
            if (*p == 'd' || *p == 'i') {
                int num = va_arg(args, int);
                char buffer[32];
                int len = sprintf(buffer, "%d", num);
                strcpy(dest, buffer);
                dest += len;
                result += len;
                p++;
            } else if (*p == 'u') {
                unsigned int num = va_arg(args, unsigned int);
                char buffer[32];
                int len = sprintf(buffer, "%u", num);
                strcpy(dest, buffer);
                dest += len;
                result += len;
                p++;
            } else if (*p == 's') {
                char* s = va_arg(args, char*);
                strcpy(dest, s);
                dest += strlen(s);
                result += strlen(s);
                p++;
            } else if (*p == 'c') {
                char ch = (char)va_arg(args, int);
                *dest = ch;
                dest++;
                result++;
                p++;
            } else if (*p == 'f') {
                double num = va_arg(args, double);
                char buffer[64];
                int len = sprintf(buffer, "%f", num);
                strcpy(dest, buffer);
                dest += len;
                result += len;
                p++;
            } else if (*p == 'x') {
                unsigned int num = va_arg(args, unsigned int);
                char buffer[32];
                int len = sprintf(buffer, "%x", num);
                strcpy(dest, buffer);
                dest += len;
                result += len;
                p++;
            } else if (*p == 'X') {
                unsigned int num = va_arg(args, unsigned int);
                char buffer[32];
                int len = sprintf(buffer, "%X", num);
                strcpy(dest, buffer);
                dest += len;
                result += len;
                p++;
            } else if (*p == 'o') {
                unsigned int num = va_arg(args, unsigned int);
                char buffer[32];
                int len = sprintf(buffer, "%o", num);
                strcpy(dest, buffer);
                dest += len;
                result += len;
                p++;
            } else {
                
                *dest = '%'; dest++;
                *dest = *p; dest++;
                result += 2;
                p++;
            }
        }
    }
    
    *dest = '\0';
    va_end(args);
    return result;
}






