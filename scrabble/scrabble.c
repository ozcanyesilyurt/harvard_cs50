#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int POINTS[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int calculatePoints(string p);
string winner(int first, int second);
int main(int argc, string argv[])
{

    string player1 = get_string("Player 1: ");
    string player2 = get_string("Player 2: ");
    int score1 = calculatePoints(player1);
    int score2 = calculatePoints(player2);
    string win = winner(score1, score2);
    printf("%s\n", win);
}
int calculatePoints(string p)
{
    int score = 0;
    for (int i = 0, n = strlen(p); i < n; i++)
    {
        if (isupper(p[i]))
        {
            score += POINTS[p[i] - 'A'];
        }
        else if (islower(p[i]))
        {
            score += POINTS[p[i] - 'a'];
        }
    }
    return score;
}
string winner(int first, int second)
{
    if (first == second)
    {
        return "Tie!";
    }
    else if (first > second)
    {
        return "Player 1 wins!";
    }
    else
    {
        return "Player 2 wins!";
    }
}
