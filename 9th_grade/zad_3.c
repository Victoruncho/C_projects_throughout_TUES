#include <stdio.h>

void strhalf(const char *str, char **ptr_to_half) {
    size_t length = 0;
    const char *ptr = str;

    while (*ptr != '\0') {
        length++;
        ptr++;
    }
    
    *ptr_to_half = (char *)(str + length / 2);
}

int main() {
    char str[] = "Wazaaap";
    char *half_ptr;

    strhalf(str, &half_ptr);

    printf("%s\n", half_ptr);

    return 0;
}
