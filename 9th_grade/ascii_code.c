#include <stdio.h>
#include <stdlib.h>

#include <stdio.h>

char high_char(char *str)
{
    char highest = '\0';
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] > highest)
        {
            highest = str[i];
        }
    }
    return highest;
}

int main()
{
    int maxLength = 100;
    char string[maxLength];

    printf("Enter a string: ");
    fgets(string, maxLength, stdin);

    for (int i = 0; string[i] != '\0'; i++)
    {
        if (string[i] == '\n')
        {
            string[i] = '\0';
            break;
        }
    }

    char highest_Char = high_char(string);

    if (highest_Char != '\0')
    {
        printf("Character with the Highest ASCII Code: %c\n", highest_Char);
    }
    else
    {
        printf("empty.\n");
    }

    return 0;
}
