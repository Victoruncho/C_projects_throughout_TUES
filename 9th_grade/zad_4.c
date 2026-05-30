#include <stdio.h>

#define ROWS 3  

void print_table(int (*array)[4], int rows) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < 4; j++) {
            printf("%d\t", *(*(array + i) + j));
        }
        printf("\n");
    }
}

int main() {
    int arr[ROWS][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}
    };

    print_table(arr, ROWS);

    return 0;
}
