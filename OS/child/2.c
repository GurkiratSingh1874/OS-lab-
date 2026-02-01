#include <stdio.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
    }
    else if (pid == 0) {
        // Child process
        for (int i = 0; i < 10; i++) {
            printf("Hello child\n");
        }
    }
    else {
        // Parent process
        for (int i = 0; i < 5; i++) {
            printf("Hello parent\n");
        }
    }

    return 0;
}
