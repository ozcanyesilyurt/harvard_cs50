#include <stdio.h>

int main(void)
{
    char x[1024];
    for (int i = 0; i < 1024; i++)
    {
        printf("%c\n", x[i]);
    }
}
