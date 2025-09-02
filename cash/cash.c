#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int cash;
    do
    {
        cash = get_int("Change owed: ");
    }
    while (cash < 0);

    int counter = 0;
    while (cash >= 25)
    {
        counter++;
        cash -= 25;
    }
    while (cash >= 10)
    {
        counter++;
        cash -= 10;
    }
    while (cash >= 5)
    {
        counter++;
        cash -= 5;
    }
    while (cash >= 1)
    {
        counter++;
        cash -= 1;
    }
    printf("%i\n", counter);
}
