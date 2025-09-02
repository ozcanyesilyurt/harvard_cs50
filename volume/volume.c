// Modifies the volume of an audio file

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Number of bytes in .wav header
const int HEADER_SIZE = 44;
void headerCopy(FILE *input, FILE *output);
void afterHeader(FILE *input, FILE *output, float *factor);
int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open files and determine scaling factor
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

    // TODO: Copy header from input file to output file
    headerCopy(input, output);
    afterHeader(input, output, &factor);

    // TODO: Read samples from input file and write updated data to output file

    // Close files
    fclose(input);
    fclose(output);
}
void headerCopy(FILE *input, FILE *output)
{
    uint8_t buffer[HEADER_SIZE];

    fread(&buffer, HEADER_SIZE, 1, input);
    fwrite(&buffer, HEADER_SIZE, 1, output);
}
void afterHeader(FILE *input, FILE *output, float *factor)
{
    short buffer;

    while (fread(&buffer, sizeof(short), 1, input) != 0)
    {
        buffer = (*factor) * buffer;
        fwrite(&buffer, sizeof(short), 1, output);
    }
}
