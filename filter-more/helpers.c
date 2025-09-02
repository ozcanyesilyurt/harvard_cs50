#include "helpers.h"
#include <math.h>
// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int h = round((float) (image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3);
            image[i][j].rgbtBlue = h;
            image[i][j].rgbtGreen = h;
            image[i][j].rgbtRed = h;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < (width / 2); j++)
        {
            RGBTRIPLE temp = image[i][j];
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = temp;
        }
    }
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int redSum = 0;
            int greenSum = 0;
            int blueSum = 0;
            int counter = 0;
            for (int a = -1; a < 2; a++)
            {
                for (int b = -1; b < 2; b++)
                {
                    int c = i + a;
                    int d = j + b;
                    if (c >= 0 && c < height && d >= 0 && d < width)
                    {
                        redSum += image[c][d].rgbtRed;
                        greenSum += image[c][d].rgbtGreen;
                        blueSum += image[c][d].rgbtBlue;
                        counter++;
                    }
                }
            }
            int avgRed = round((float) redSum / counter);
            int avgGreen = round((float) greenSum / counter);
            int avgBlue = round((float) blueSum / counter);
            temp[i][j].rgbtBlue = avgBlue;
            temp[i][j].rgbtGreen = avgGreen;
            temp[i][j].rgbtRed = avgRed;
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = temp[i][j];
        }
    }
}
// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int gxRed = 0;
            int gxBlue = 0;
            int gxGreen = 0;
            int gyRed = 0;
            int gyBlue = 0;
            int gyGreen = 0;
            for (int a = -1; a < 2; a++)
            {
                for (int b = -1; b < 2; b++)
                {
                    int c = i + a;
                    int d = j + b;
                    if (c >= 0 && c < height && d >= 0 && d < width)
                    {
                        if (a == -1 && b == -1)
                        {
                            gxRed += -1 * image[c][d].rgbtRed;
                            gxBlue += -1 * image[c][d].rgbtBlue;
                            gxGreen += -1 * image[c][d].rgbtGreen;

                            gyRed += -1 * image[c][d].rgbtRed;
                            gyBlue += -1 * image[c][d].rgbtBlue;
                            gyGreen += -1 * image[c][d].rgbtGreen;
                        }
                        if (a == -1 && b == 0)
                        {
                            gxRed += 0 * image[c][d].rgbtRed;
                            gxBlue += 0 * image[c][d].rgbtBlue;
                            gxGreen += 0 * image[c][d].rgbtGreen;

                            gyRed += -2 * image[c][d].rgbtRed;
                            gyBlue += -2 * image[c][d].rgbtBlue;
                            gyGreen += -2 * image[c][d].rgbtGreen;
                        }
                        if (a == -1 && b == 1)
                        {
                            gxRed += 1 * image[c][d].rgbtRed;
                            gxBlue += 1 * image[c][d].rgbtBlue;
                            gxGreen += 1 * image[c][d].rgbtGreen;

                            gyRed += -1 * image[c][d].rgbtRed;
                            gyBlue += -1 * image[c][d].rgbtBlue;
                            gyGreen += -1 * image[c][d].rgbtGreen;
                        }
                        if (a == 0 && b == -1)
                        {
                            gxRed += -2 * image[c][d].rgbtRed;
                            gxBlue += -2 * image[c][d].rgbtBlue;
                            gxGreen += -2 * image[c][d].rgbtGreen;

                            gyRed += 0 * image[c][d].rgbtRed;
                            gyBlue += 0 * image[c][d].rgbtBlue;
                            gyGreen += 0 * image[c][d].rgbtGreen;
                        }
                        if (a == 0 && b == 0)
                        {
                            gxRed += 0 * image[c][d].rgbtRed;
                            gxBlue += 0 * image[c][d].rgbtBlue;
                            gxGreen += 0 * image[c][d].rgbtGreen;

                            gyRed += 0 * image[c][d].rgbtRed;
                            gyBlue += 0 * image[c][d].rgbtBlue;
                            gyGreen += 0 * image[c][d].rgbtGreen;
                        }
                        if (a == 0 && b == 1)
                        {
                            gxRed += 2 * image[c][d].rgbtRed;
                            gxBlue += 2 * image[c][d].rgbtBlue;
                            gxGreen += 2 * image[c][d].rgbtGreen;

                            gyRed += 0 * image[c][d].rgbtRed;
                            gyBlue += 0 * image[c][d].rgbtBlue;
                            gyGreen += 0 * image[c][d].rgbtGreen;
                        }
                        if (a == 1 && b == -1)
                        {
                            gxRed += -1 * image[c][d].rgbtRed;
                            gxBlue += -1 * image[c][d].rgbtBlue;
                            gxGreen += -1 * image[c][d].rgbtGreen;

                            gyRed += 1 * image[c][d].rgbtRed;
                            gyBlue += 1 * image[c][d].rgbtBlue;
                            gyGreen += 1 * image[c][d].rgbtGreen;
                        }
                        if (a == 1 && b == 0)
                        {
                            gxRed += 0 * image[c][d].rgbtRed;
                            gxBlue += 0 * image[c][d].rgbtBlue;
                            gxGreen += 0 * image[c][d].rgbtGreen;

                            gyRed += 2 * image[c][d].rgbtRed;
                            gyBlue += 2 * image[c][d].rgbtBlue;
                            gyGreen += 2 * image[c][d].rgbtGreen;
                        }
                        if (a == 1 && b == 1)
                        {
                            gxRed += 1 * image[c][d].rgbtRed;
                            gxBlue += 1 * image[c][d].rgbtBlue;
                            gxGreen += 1 * image[c][d].rgbtGreen;

                            gyRed += 1 * image[c][d].rgbtRed;
                            gyBlue += 1 * image[c][d].rgbtBlue;
                            gyGreen += 1 * image[c][d].rgbtGreen;
                        }
                    }
                }
            }
            uint8_t sobelRed;
            uint8_t sobelGreen;
            uint8_t sobelBlue;

            int sobelRedTemp = round(sqrt(gxRed * gxRed + gyRed * gyRed));
            int sobelGreenTemp = round(sqrt(gxGreen * gxGreen + gyGreen * gyGreen));
            int sobelBlueTemp = round(sqrt(gxBlue * gxBlue + gyBlue * gyBlue));
            if (sobelRedTemp > 255)
            {
                sobelRed = 255;
            }
            else
            {
                sobelRed = sobelRedTemp;
            }
            if (sobelGreenTemp > 255)
            {
                sobelGreen = 255;
            }
            else
            {
                sobelGreen = sobelGreenTemp;
            }
            if (sobelBlueTemp > 255)
            {
                sobelBlue = 255;
            }
            else
            {
                sobelBlue = sobelBlueTemp;
            }
            temp[i][j].rgbtBlue = sobelBlue;
            temp[i][j].rgbtGreen = sobelGreen;
            temp[i][j].rgbtRed = sobelRed;
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = temp[i][j];
        }
    }
}
