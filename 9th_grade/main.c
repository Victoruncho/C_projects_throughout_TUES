#include <stdio.h>
#include <stdlib.h>

int main ()
{
    int SIZE, c;

    printf(" SIZE =");
    scanf("%d", &SIZE);

    int numbers[SIZE];

    for(int i = 0; i < SIZE; i++){
        printf("number - ");
        scanf("%d", &numbers[i]);
    }

    for(int i = 0; i < SIZE; i ++){
        int min = i;
        for(int j = i + 1; j < SIZE; j ++){
            if( numbers[min] > numbers[j]){
                min = j;
            }
        }

        c = numbers[min];
        numbers[min] = numbers[i];
        numbers[i] = c;

    }

    int digit, l = 0, r = SIZE - 1, mid = (l + r) / 2, ok = 0;

    do{
      printf(" digit =");
      scanf("%d", &digit);
    }while((digit < 1) || (digit > 9));

    for(int i = 0; i < SIZE; i++){
        if(digit == numbers[i]){
            ok = 1;
            break;
        }

}
    if( ok = 1){
        while( l <= r ){
            if(numbers[l] == digit){
                printf("%d", l);
                break;
            }else if(numbers[mid] < digit){
                l = mid + 1;
            }else if(numbers[mid] > digit){
                r = mid - 1;
            }else if(numbers[r] == digit){
                printf("%d", r);
                break;
            }
        }
    } else return -1;


}
