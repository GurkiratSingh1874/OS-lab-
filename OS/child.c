#include <stdio.h>
#include <unistd.h>

int main()
{
    for (int i = 0; i < 3; i++)
    {
        pid_t pid;
        pid = fork();

        if (pid == -1)
            continue;

        else if(pid == 0)
        {
            printf("child process id : %d\n", getpid());
            printf("parent process id : %d\n", getppid());

            return 0;
        }
    }
    return 0;
}