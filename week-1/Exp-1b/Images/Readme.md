# Experiment 1
# 1(b).Simulate UNIX commands like cp,ls,grep,etc.,
# Aim
To Simulate UNIX commands like cp,ls,grep,etc.,
# 1.COPY COMMAND
# Source code
#include <stdio.h>
int main()
{
    FILE *src, *dest;
    char ch, source[100], target[100];

    printf("Enter source file name: ");
    scanf("%s", source);

    printf("Enter destination file name: ");
    scanf("%s", target);

    src = fopen(source, "r");

    if (src == NULL)
    {
        printf("Source file not found\n");
        return 1;
    }

    dest = fopen(target, "w");

    if (dest == NULL)
    {
        printf("Cannot create destination file\n");
        fclose(src);
        return 1;
    }

    while ((ch = fgetc(src)) != EOF)
    {
        fputc(ch, dest);
    }

    printf("File copied successfully\n");

    fclose(src);
    fclose(dest);

    return 0;
}

# Execution:
gcc cp.c -o cp
./cp
# OUTPUT
![OUTPUT](cp.png)
# 2.LS COMMAND
# SOURCE CODE
 #include <stdio.h>
 #include <dirent.h>

int main()
{
    DIR *dir;
    struct dirent *entry;

    dir = opendir(".");

    if (dir == NULL)
    {
        printf("Unable to open directory");
        return 1;
    }

    printf("Files in current directory:\n");

    while ((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);

    return 0;
}

# Execution:
gcc ls.c -o ls
./ls
# OUTPUT
![OUTPUT](lsc.png)
# 3.GREP COMMAND
# SOURCE CODE
#include <stdio.h>
#include <string.h>

int main()
{
    FILE *fp;
    char filename[100], word[100], line[500];

    printf("Enter file name: ");
    scanf("%99s", filename);

    printf("Enter word to search: ");
    scanf("%99s", word);

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("File not found");
        return 1;
    }

    printf("Matching lines:\n");

    while (fgets(line, sizeof(line), fp))
    {
        if (strstr(line, word) != NULL)
        {
            printf("%s", line);
        }
    }

    fclose(fp);
    return 0;
}

# Execution:
gcc grep.c -o grep
./grep
# OUTPUT
![OUTPUT](grep.png)
# 4.TOUCH COMMAND
# SOURCE CODE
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

# Execution:
gcc touch.c -o touch
./touch
# OUTPUT
![OUTPUT](touch.png)
# 5.CAT COMMAND
# SOURCE CODE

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

# Execution:
gcc cat.c -o cat
./cat
# OUTPUT
![OUTPUT](catc.png)
## RESULT
Thus, the UNIX commands cp, ls, grep, touch and cat were successfully simulated using C programming.
