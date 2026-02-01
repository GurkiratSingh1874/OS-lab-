#include <stdio.h>
#include <unistd.h>

int main() {
    for (int i = 0; i < 3; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            printf("Fork failed\n");
        }
        else if (pid == 0) {
            // Child process
            printf("Child %d → PID: %d, PPID: %d\n", i+1, getpid(), getppid());
            return 0; // Important so child doesn't continue loop
        }
        else {
            // Parent continues loop
        }
    }

    // Parent process
    printf("Parent → PID: %d\n", getpid());
    return 0;
}
