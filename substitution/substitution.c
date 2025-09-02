#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool checkKey(string key, int args, string program);
bool checkAlphabet(string key);
bool checkOneWord(int args);
bool checkChar(string key);
bool checkDuplicate(string key);

int main(int args, string argv[])
{
    if (!(checkKey(argv[1], args, argv[0])))
    {
        return 1;
    }

    string text = get_string("plaintext: ");
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (isupper(text[i]))
        {
            text[i] = toupper(argv[1][text[i] - 'A']);
        }
        else if (islower(text[i]))
        {
            text[i] = tolower(argv[1][text[i] - 'a']);
        }
    }
    printf("ciphertext: %s\n", text);
}
bool checkKey(string key, int args, string program)
{
    if (!(checkOneWord(args)))
    {
        printf("Usage: %s key\n", program);
        return false;
    }
    if (!(checkChar(key)))
    {
        printf("Key must contain 26 characters.\n");
        return false;
    }
    if (!(checkAlphabet(key)))
    {
        printf("Key must only contain letters of the alphabet.\n");
        return false;
    }
    if (!(checkDuplicate(key)))
    {
        printf("Key contains duplicates.\n");
        return false;
    }
    return true;
}
bool checkAlphabet(string key)
{
    for (int i = 0, n = strlen(key); i < n; i++)
    {
        if (!((toupper(key[i]) >= 'A' && toupper(key[i]) <= 'Z')))
        {
            return false;
        }
    }
    return true;
}

bool checkOneWord(int args)
{
    if (args == 2)
    {
        return true;
    }
    return false;
}

bool checkChar(string key)
{
    if (strlen(key) == 26)
    {
        return true;
    }
    return false;
}
bool checkDuplicate(string key)
{

    for (int i = 0; i < 26; i++)
    {
        for (int j = i + 1; j < 26; j++)
        {
            if (key[i] == key[j])
            {
                return false;
            }
        }
    }
    return true;
}
