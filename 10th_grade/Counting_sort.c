#include <stdio.h>
#include <stdlib.h>

void printArr(int arr[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
}

int find_max_element(int arr[], int count){
    int max = arr[0];
    for (int i = 1; i < count; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

void countingSort(int array[], int size, int position) {
    int* output = malloc(size * sizeof(int));
    int count[10] = {0};

    for (int i = 0; i < size; i++){
        int index = (array[i] / position) % 10;
        count[index] ++;
    }

    for (int i = 1; i < 10; i ++){
        count[i] += count[i - 1]; 
    }

    for (int i = size - 1; i >= 0; i--){
        int index = (array[i] / position) % 10;
        output[count[index] -1] = array[i];
        count[index] --;
    }

    for (int i = 0; i < size; i++){
        array[i] = output[i];
    }
}

int radixSort(int *array, int count){
    int max_element = find_max_element(array, count);
    for(int position = 1; max_element / position > 0; position = position * 10){
        countingSort(array, count, position);
    }
}

int main()
{
    int arr[9] = {5, 21, 5, 43, 10, 22, 54, 155, 129};
 
    radixSort(arr, 9);
    printArr(arr, 9);
    printf("\n");

    return 0;
}