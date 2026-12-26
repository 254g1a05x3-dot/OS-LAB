#include <stdio.h>

int main()
{
    FILE *fp1, *fp2;
    int ch;
    char source[100], destination[100];

    printf("Enter source file name: ");
    scanf("%99s", source);

    printf("Enter destination file name: ");
    scanf("%99s", destination);

    fp1 = fopen(source, "r");

    if (fp1 == NULL)
    {
        printf("Source file not found");
        return 1;
    }

    fp2 = fopen(destination, "w");

    if (fp2 == NULL)
    {
        printf("Cannot create destination file");
        fclose(fp1);
        return 1;
    }

    while ((ch = fgetc(fp1)) != EOF)
    {
        fputc(ch, fp2);
    }

    printf("File copied successfully");

    fclose(fp1);
    fclose(fp2);

    return 0;
}