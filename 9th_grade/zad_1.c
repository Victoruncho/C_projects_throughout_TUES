#include <stdio.h>

size_t string_length(const char *str) {
    const char *ptr = str; 
    while (*ptr != '\0') { 
        ptr++; 
    }
    return ptr - str; 
}

int main() {
    char str[] = "Wazaap!";
    size_t length = string_length(str);
    printf("Result : %zu\n", length);
    return 0;
}
