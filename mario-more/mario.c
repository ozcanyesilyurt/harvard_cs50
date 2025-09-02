#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int positiveNumber;
    do
    {
        positiveNumber = get_int("Give a positive number between 1-8 inclusive: ");
    }
    while (positiveNumber < 1 || positiveNumber > 8);

    for (int i = 1; positiveNumber >= i; i++)
    {
        for (int y = positiveNumber - i; y > 0; y--)
        {
            printf(" ");
        }
        for (int z = 0; z < i; z++)
        {
            printf("#");
        }
        for (int x = 0; x <= 1; x++)
        {
            printf(" ");
        }
        for (int z = 0; z < i; z++)
        {
            printf("#");
        }
        printf("\n");
    }
}
