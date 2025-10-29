#include "2.2.h"
#if defined(__APPLE__) && defined(__MACH__)
    #define OS_MACOS 1
    #define OS_LINUX 0
#elif defined(__linux__)
    #define OS_MACOS 0
    #define OS_LINUX 1
#else
    #define OS_MACOS 0
    #define OS_LINUX 0
#endif


#define ERROR_MESSAGES_COMMON \
    [0] = "Success", \
    [1] = "Operation not permitted", \
    [2] = "No such file or directory", \
    [3] = "No such process", \
    [4] = "Interrupted system call", \
    [5] = "Input/output error", \
    [6] = "Device not configured", \
    [7] = "Argument list too long", \
    [8] = "Exec format error", \
    [9] = "Bad file descriptor", \
    [10] = "No child processes", \
    [11] = "Resource deadlock avoided", \
    [12] = "Cannot allocate memory", \
    [13] = "Permission denied", \
    [14] = "Bad address", \
    [15] = "Block device required", \
    [16] = "Resource busy", \
    [17] = "File exists", \
    [18] = "Cross-device link", \
    [19] = "Operation not supported by device", \
    [20] = "Not a directory", \
    [21] = "Is a directory", \
    [22] = "Invalid argument", \
    [23] = "Too many open files in system", \
    [24] = "Too many open files", \
    [25] = "Inappropriate ioctl for device", \
    [26] = "Text file busy", \
    [27] = "File too large", \
    [28] = "No space left on device", \
    [29] = "Illegal seek", \
    [30] = "Read-only file system", \
    [31] = "Too many links", \
    [32] = "Broken pipe", \
    [33] = "Numerical argument out of domain", \
    [34] = "Result too large"

#if OS_MACOS
    // macOS specific error messages
    #define ERROR_MESSAGES \
        ERROR_MESSAGES_COMMON, \
        [35] = "Resource temporarily unavailable", \
        [36] = "Operation now in progress", \
        [37] = "Operation already in progress", \
        [38] = "Socket operation on non-socket", \
        [39] = "Destination address required", \
        [40] = "Message too long", \
        [41] = "Protocol wrong type for socket", \
        [42] = "Protocol not available", \
        [43] = "Protocol not supported", \
        [44] = "Socket type not supported", \
        [45] = "Operation not supported", \
        [46] = "Protocol family not supported", \
        [47] = "Address family not supported by protocol family", \
        [48] = "Address already in use", \
        [49] = "Can't assign requested address", \
        [50] = "Network is down", \
        [51] = "Network is unreachable", \
        [52] = "Network dropped connection on reset", \
        [53] = "Software caused connection abort", \
        [54] = "Connection reset by peer", \
        [55] = "No buffer space available", \
        [56] = "Socket is already connected", \
        [57] = "Socket is not connected", \
        [58] = "Can't send after socket shutdown", \
        [59] = "Too many references: can't splice", \
        [60] = "Operation timed out", \
        [61] = "Connection refused", \
        [62] = "Too many levels of symbolic links", \
        [63] = "File name too long", \
        [64] = "Host is down", \
        [65] = "No route to host", \
        [66] = "Directory not empty", \
        [67] = "Too many processes", \
        [68] = "Too many users", \
        [69] = "Disc quota exceeded", \
        [70] = "Stale NFS file handle", \
        [71] = "Too many levels of remote in path", \
        [72] = "RPC struct is bad", \
        [73] = "RPC version wrong", \
        [74] = "RPC prog. not avail", \
        [75] = "Program version wrong", \
        [76] = "Bad procedure for program", \
        [77] = "No locks available", \
        [78] = "Function not implemented", \
        [79] = "Inappropriate file type or format", \
        [80] = "Authentication error", \
        [81] = "Need authenticator", \
        [82] = "Device power is off", \
        [83] = "Device error", \
        [84] = "Value too large to be stored in data type", \
        [85] = "Bad executable (or shared library)", \
        [86] = "Bad CPU type in executable", \
        [87] = "Shared library version mismatch", \
        [88] = "Malformed Mach-o file", \
        [89] = "Operation canceled", \
        [90] = "Identifier removed", \
        [91] = "No message of desired type", \
        [92] = "Illegal byte sequence", \
        [93] = "Attribute not found", \
        [94] = "Bad message", \
        [95] = "EMULTIHOP (Reserved)", \
        [96] = "No message available on STREAM", \
        [97] = "ENOLINK (Reserved)", \
        [98] = "No STREAM resources", \
        [99] = "Not a STREAM", \
        [100] = "Protocol error", \
        [101] = "STREAM ioctl timeout", \
        [102] = "Operation not supported on socket", \
        [103] = "Policy not found", \
        [104] = "State not recoverable", \
        [105] = "Previous owner died", \
        [106] = "Interface output queue is full"

    #define MAX_ERRNO 106
    static const char *error_messages[] = {ERROR_MESSAGES};

#elif OS_LINUX

    #define ERROR_MESSAGES \
        ERROR_MESSAGES_COMMON, \
        [35] = "Resource deadlock avoided", \
        [36] = "File name too long", \
        [37] = "No locks available", \
        [38] = "Function not implemented", \
        [39] = "Directory not empty", \
        [40] = "Too many levels of symbolic links", \
        [41] = "Unknown error 41", \
        [42] = "No message of desired type", \
        [43] = "Identifier removed", \
        [44] = "Channel number out of range", \
        [45] = "Level 2 not synchronized", \
        [46] = "Level 3 halted", \
        [47] = "Level 3 reset", \
        [48] = "Link number out of range", \
        [49] = "Protocol driver not attached", \
        [50] = "No CSI structure available", \
        [51] = "Level 2 halted", \
        [52] = "Invalid exchange", \
        [53] = "Invalid request descriptor", \
        [54] = "Exchange full", \
        [55] = "No anode", \
        [56] = "Invalid request code", \
        [57] = "Invalid slot", \
        [58] = "Unknown error 58", \
        [59] = "Bad font file format", \
        [60] = "Device not a stream", \
        [61] = "No data available", \
        [62] = "Timer expired", \
        [63] = "Out of streams resources", \
        [64] = "Machine is not on the network", \
        [65] = "Package not installed", \
        [66] = "Object is remote", \
        [67] = "Link has been severed", \
        [68] = "Advertise error", \
        [69] = "Srmount error", \
        [70] = "Communication error on send", \
        [71] = "Protocol error", \
        [72] = "Multihop attempted", \
        [73] = "RFS specific error", \
        [74] = "Bad message", \
        [75] = "Value too large for defined data type", \
        [76] = "Name not unique on network", \
        [77] = "File descriptor in bad state", \
        [78] = "Remote address changed", \
        [79] = "Can not access a needed shared library", \
        [80] = "Accessing a corrupted shared library", \
        [81] = ".lib section in a.out corrupted", \
        [82] = "Attempting to link in too many shared libraries", \
        [83] = "Cannot exec a shared library directly", \
        [84] = "Invalid or incomplete multibyte or wide character", \
        [85] = "Interrupted system call should be restarted", \
        [86] = "Streams pipe error", \
        [87] = "Too many users", \
        [88] = "Socket operation on non-socket", \
        [89] = "Destination address required", \
        [90] = "Message too long", \
        [91] = "Protocol wrong type for socket", \
        [92] = "Protocol not available", \
        [93] = "Protocol not supported", \
        [94] = "Socket type not supported", \
        [95] = "Operation not supported", \
        [96] = "Protocol family not supported", \
        [97] = "Address family not supported by protocol", \
        [98] = "Address already in use", \
        [99] = "Cannot assign requested address", \
        [100] = "Network is down", \
        [101] = "Network is unreachable", \
        [102] = "Network dropped connection because of reset", \
        [103] = "Software caused connection abort", \
        [104] = "Connection reset by peer", \
        [105] = "No buffer space available", \
        [106] = "Transport endpoint is already connected", \
        [107] = "Transport endpoint is not connected", \
        [108] = "Cannot send after transport endpoint shutdown", \
        [109] = "Too many references: cannot splice", \
        [110] = "Connection timed out", \
        [111] = "Connection refused", \
        [112] = "Host is down", \
        [113] = "No route to host", \
        [114] = "Operation already in progress", \
        [115] = "Operation now in progress", \
        [116] = "Stale file handle", \
        [117] = "Structure needs cleaning", \
        [118] = "Not a XENIX named type file", \
        [119] = "No XENIX semaphores available", \
        [120] = "Is a named type file", \
        [121] = "Remote I/O error", \
        [122] = "Disk quota exceeded", \
        [123] = "No medium found", \
        [124] = "Wrong medium type", \
        [125] = "Operation canceled", \
        [126] = "Required key not available", \
        [127] = "Key has expired", \
        [128] = "Key has been revoked", \
        [129] = "Key was rejected by service", \
        [130] = "Owner died", \
        [131] = "State not recoverable", \
        [132] = "Operation not possible due to RF-kill", \
        [133] = "Memory page has hardware error"

    #define MAX_ERRNO 133
    static const char *error_messages[] = {ERROR_MESSAGES};
#endif


void *memchr(const void *str, int c, size_t n) {
    if (str == NULL) {
        return NULL;
    }
    
    const unsigned char *p = (const unsigned char *)str;
    unsigned char uc = (unsigned char)c;
    
    for (size_t i = 0; i < n; i++) {
        if (p[i] == uc) {
            return (void *)(p + i);
        }
    }
    
    return NULL;
}

int memcmp(const void *str1, const void *str2, size_t n) {
    if (str1 == NULL || str2 == NULL) {
        return -1; 
    }
    
    const unsigned char *p1 = (const unsigned char *)str1;
    const unsigned char *p2 = (const unsigned char *)str2;
    
    for (size_t i = 0; i < n; i++) {
        if (p1[i] != p2[i]) {
            return p1[i] - p2[i];
        }
    }
    
    return 0;
}

void *memcpy(void *dest, const void *src, size_t n) {
    if (dest == NULL || src == NULL) {
        return dest;
    }
    
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;
    
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
    
    return dest;
}

void *memset(void *str, int c, size_t n) {
    if (str == NULL) {
        return NULL;
    }
    
    unsigned char *p = (unsigned char *)str;
    unsigned char uc = (unsigned char)c;
    
    for (size_t i = 0; i < n; i++) {
        p[i] = uc;
    }
    
    return str;
}

char *strncat(char *dest, const char *src, size_t n) {
    if (dest == NULL || src == NULL) {
        return dest;
    }
    
    char *dest_begin = dest;
    
    while (*dest != '\0') {
        dest++;
    }
    
    size_t i = 0;
    while (i < n && src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
    
    return dest_begin;
}

char *strchr(const char *str, int c) {
    if (str == NULL) {
        return NULL;
    }

    unsigned char uc = (unsigned char)c;
    
    while (*str != '\0') {
        if (*str == uc) {
            return (char *)str;
        }
        str++;
    }

    if (uc == '\0') {
        return (char *)str;
    }
    
    return NULL;
}

int strncmp(const char *str1, const char *str2, size_t n) {
    if (str1 == NULL || str2 == NULL) {
        return -1; 
    }
    
    if (n == 0) {
        return 0;
    }
    
    while (n-- > 0 && *str1 && *str2) {
        if (*str1 != *str2) {
            return (unsigned char)*str1 - (unsigned char)*str2;
        }
        str1++;
        str2++;
    }

    if (n == (size_t)-1) {
        return 0;
    }
    
    return (unsigned char)*str1 - (unsigned char)*str2;
}

char *strncpy(char *dest, const char *src, size_t n) {
    if (dest == NULL || src == NULL) {
        return dest;
    }
    
    char *dest_begin = dest;
    size_t i, index;
    
    for (i = 0; i < n && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    index = i;
    for (i = index; i < n; i++) {
        dest[i] = '\0';
    }
    
    return dest_begin;
}

size_t strcspn(const char *str1, const char *str2) {
    if (str1 == NULL || str2 == NULL) {
        return 0;
    }

    const char *p1, *p2;
    for (p1 = str1; *p1 != '\0'; p1++) {
        for (p2 = str2; *p2 != '\0'; p2++) {
            if (*p1 == *p2) {
                return p1 - str1;
            }
        }
    }
    
    return p1 - str1;
}

char *strerror(int errnum) {
    #ifdef MAX_ERRNO
    if (errnum < 0 || errnum > MAX_ERRNO) {
        return "Unknown error";
    }   
    return (char *)error_messages[errnum];
    #else
    return "Error messages not available";
    #endif
}

size_t strlen(const char *str) {
    if (str == NULL) {
        return 0;
    }
         
    size_t length = 0;
    while (*str != '\0') {
        length++;
        str++;
    }

    return length;
}

char *strpbrk(const char *str1, const char *str2) {
    if (str1 == NULL || str2 == NULL) {
        return NULL;
    }
    
    for (const char *s1 = str1; *s1 != '\0'; s1++) {
        for (const char *s2 = str2; *s2 != '\0'; s2++) {
            if (*s1 == *s2) {
                return (char *)s1;  
            }
        }
    }
    
    return NULL; 
}

char *strrchr(const char *str, int c) {
    if (str == NULL) {
        return NULL;
    }

    const char *last_occurrence = NULL;
    unsigned char uc = (unsigned char)c;
    
    while (*str != '\0') {
        if (*str == uc) {
            last_occurrence = str;  
        }
        str++;
    }
    
    if (uc == '\0') {
        return (char *)str;  
    }
    
    return (char *)last_occurrence;
}

char *strstr(const char *haystack, const char *needle) {
    if (haystack == NULL || needle == NULL) {
        return NULL;
    }

    if (*needle == '\0') {
        return (char *)haystack;
    }
    
    if (*haystack == '\0') {
        return NULL;
    }
    
    for (const char *h = haystack; *h != '\0'; h++) {
        const char *h_ptr = h;
        const char *n_ptr = needle;
        
        while (*n_ptr != '\0' && *h_ptr != '\0' && *h_ptr == *n_ptr) {
            h_ptr++;
            n_ptr++;
        }
        
        if (*n_ptr == '\0') {
            return (char *)h;
        }
        
        if (*h_ptr == '\0') {
            break;
        }
    }
    
    return NULL;
}

static char *save_ptr = NULL;

char *strtok(char *str, const char *delim) {
    if (delim == NULL) {
        return NULL;
    }

    if (str != NULL) {
        save_ptr = str;
    }

    if (save_ptr == NULL || *save_ptr == '\0') {
        return NULL;
    }

    char *token_start = save_ptr;
    while (*token_start != '\0') {
        const char *d = delim;
        int is_delim = 0;

        while (*d != '\0') {
            if (*token_start == *d) {
                is_delim = 1;
                break;
            }
            d++;
        }
        
        if (!is_delim) {
            break;  
        }
        token_start++;
    }

    if (*token_start == '\0') {
        save_ptr = token_start;
        return NULL;
    }

    char *token_end = token_start;
    while (*token_end != '\0') {
        const char *d = delim;
        int is_delim = 0;
        
        while (*d != '\0') {
            if (*token_end == *d) {
                is_delim = 1;
                break;
            }
            d++;
        }
        
        if (is_delim) {
            break;  
        }
        token_end++;
    }
    
    if (*token_end == '\0') {
        save_ptr = token_end;
    } else {
        *token_end = '\0';  
        save_ptr = token_end + 1;
    }
    
    return token_start;
}