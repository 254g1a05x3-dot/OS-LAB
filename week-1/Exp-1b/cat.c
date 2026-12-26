#include <stdio.h>

int main()
{
    FILE *fp;
    char filename[100];
    int ch;

    printf("Enter file name: ");
    scanf("%99s", filename);

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("File not found");
        return 1;
    }

    printf("File contents:\n");

    while ((ch = fgetc(fp)) != EOF)
    {
        putchar(ch);
    }

    fclose(fp);

    return 0;
}