#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
bool inputChecker(int argc);
void recover(char *argv);
bool JPGChecker(uint8_t *buffer);
int main(int argc, char *argv[])
{
    if (!inputChecker(argc))
    {
        return 1;
    }
    recover(argv[1]);
    return 0;
}

bool inputChecker(int argc)
{
    if (argc != 2)
    {
        printf("Usage: ./recover image\n");
        return false;
    }
    return true;
}

void recover(char *argv)
{
    FILE *inputFile = fopen(argv, "rb");
    if (inputFile == NULL)
    {
        printf("Could not open file.\n");
        return;
    }

    uint8_t buffer[512];
    int counter = 0;
    bool writeMode = false;
    FILE *outputFile = NULL;
    while (fread(buffer, 512, 1, inputFile) != 0)
    {
        if (JPGChecker(buffer))
        {
            writeMode = false;
            if (outputFile != NULL)
            {
                fclose(outputFile);
            }
            if (!writeMode)
            {
                char filename[8];

                sprintf(filename, "%03i.jpg", counter);
                outputFile = fopen(filename, "wb");
                if (outputFile == NULL)
                {
                    fclose(inputFile);
                    printf("Could not generate output file.\n");
                    return;
                }
                counter++;
                writeMode = true;
            }
        }
        if (writeMode)
        {
            fwrite(buffer, 512, 1, outputFile);
        }
    }
    if (inputFile != NULL)
    {
        fclose(inputFile);
    }
    if (outputFile != NULL)
    {
        fclose(outputFile);
    }
}
bool JPGChecker(uint8_t *buffer)
{
    if (!(buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff))
    {
        return false;
    }
    uint8_t jpgIdLast[16] = {0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef};
    for (int i = 0; i < 16; i++)
    {
        if (buffer[3] == jpgIdLast[i])
        {
            return true;
        }
    }
    return false;
}
