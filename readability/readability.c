#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

float calculate(string text);
void grade(float score);

int main(int argc, string argv[])
{
    string text = get_string("Text: ");

    grade(calculate(text));
}
float calculate(string text)
{
    int letterCounter = 0;
    int sentenceCounter = 0;
    int wordCounter = 0;
    // every char
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        // sentence
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            sentenceCounter++;
            
            if (text[i + 1] == '\0')
            {
                wordCounter++;
            }
        }
        else if (text[i] == ' ')
        {
            wordCounter++;
        }
        // letter
        else if (((int) text[i] >= 65 && (int) text[i] <= 90) || ((int) text[i] >= 97 && (int) text[i] <= 122))
        {
            letterCounter++;
        }
    }
    return 0.0588 * (((float) letterCounter / wordCounter) * 100) - 0.296 * (((float) sentenceCounter / wordCounter) * 100) - 15.8;
}
void grade(float score)
{
    if (score < 0)
    {
        printf("Before Grade 1\n");
    }
    else if (score > 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", (int) round(score));
    }
}
