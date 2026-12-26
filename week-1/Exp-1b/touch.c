#include <stdio.h>

int main()
{
    FILE *fp;
    char filename[100];

    printf("Enter file name: ");
    scanf("%99s", filename);

    fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("File creation failed");
        return 1;
    }

    printf("File created successfully");

    fclose(fp);

    return 0;
}