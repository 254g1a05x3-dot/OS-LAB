#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

void print_permissions(mode_t mode)
{
    printf("Permissions: ");

    printf("%c", (mode & S_IRUSR) ? 'r' : '-');
    printf("%c", (mode & S_IWUSR) ? 'w' : '-');
    printf("%c", (mode & S_IXUSR) ? 'x' : '-');

    printf("%c", (mode & S_IRGRP) ? 'r' : '-');
    printf("%c", (mode & S_IWGRP) ? 'w' : '-');
    printf("%c", (mode & S_IXGRP) ? 'x' : '-');

    printf("%c", (mode & S_IROTH) ? 'r' : '-');
    printf("%c", (mode & S_IWOTH) ? 'w' : '-');
    printf("%c\n", (mode & S_IXOTH) ? 'x' : '-');
}

void list_directory(const char *path)
{
    DIR *dir;
    struct dirent *entry;

    dir = opendir(path);

    if (dir == NULL)
    {
        perror("opendir failed");
        return;
    }

    printf("\nDirectory contents of %s:\n", path);

    while ((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);
}

int main()
{
    pid_t pid;
    int status;

    printf("UNIX System Calls Demonstration\n");

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        exit(1);
    }
    else if (pid == 0)
    {
        printf("\nChild Process PID: %d\n", getpid());
        execlp("ls", "ls", NULL);
        perror("Exec failed");
        exit(1);
    }
    else
    {
        printf("\nParent Process PID: %d\n", getpid());

        wait(&status);

        if (WIFEXITED(status))
        {
            printf("Child exited with status: %d\n",
                   WEXITSTATUS(status));
        }
    }

    struct stat file_info;

    if (stat("example.txt", &file_info) == 0)
    {
        printf("\nFile information:\n");
        printf("File size: %ld bytes\n", (long)file_info.st_size);
        print_permissions(file_info.st_mode);
    }
    else
    {
        perror("stat failed");
    }

    list_directory(".");

    int fd = open("testfile.txt",
                  O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd < 0)
    {
        perror("open failed");
        exit(1);
    }

    write(fd, "Hello, this is a test file!", 27);

    printf("\nData written successfully.\n");

    close(fd);

    printf("File closed successfully.\n");

    exit(0);
}