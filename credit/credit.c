#include <cs50.h>
#include <stdio.h>

int main(void)
{
    long input;

    do
    {
        input = get_long("Give credit card number: ");
    }
    while (input < 10000000000000 || input > 10000000000000000);
}
int sum = 0;

while (input > 100)
{
    sum = sum + (2 * ((input / 10) % 10));
}
if ((sum % 10) == 0)
{

}
