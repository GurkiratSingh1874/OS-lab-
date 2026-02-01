#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
    }
    else if (pid == 0) {
        // Child process
        printf("Child → PID: %d, PPID: %d\n", getpid(), getppid());
    }
    else {
        // Parent waits
        wait(NULL);
        printf("Parent → PID: %d, Child PID: %d\n", getpid(), pid);
    }

    return 0;
}
