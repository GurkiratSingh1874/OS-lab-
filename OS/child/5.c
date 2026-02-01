#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t c1, c2;

    c1 = fork();

    if (c1 == 0) {
        printf("Child 1 → PID: %d\n", getpid());
        return 0;
    } 
    else {
        c2 = fork();
        if (c2 == 0) {
            printf("Child 2 → PID: %d\n", getpid());
            return 0;
        } 
        else {
            // Parent waits only for first child
            waitpid(c1, NULL, 0);
            printf("Parent waited for Child 1\n");
        }
    }
    return 0;
}
