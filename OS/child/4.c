#include <stdio.h>
#include <unistd.h>

int main() {
    int arr[] = {1, 4, 5, 8, 9, 11, 20};
    int n = sizeof(arr) / sizeof(arr[0]);

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
    }
    else if (pid == 0) {
        // Child process → count odd numbers
        int odd = 0;
        for (int i = 0; i < n; i++) {
            if (arr[i] % 2 != 0)
                odd++;
        }
        printf("Child: Count of odd numbers = %d\n", odd);
    }
    else {
        // Parent waits for child
        wait(NULL);

        // Parent process → count even numbers
        int even = 0;
        for (int i = 0; i < n; i++) {
            if (arr[i] % 2 == 0)
                even++;
        }
        printf("Parent: Count of even numbers = %d\n", even);
    }

    return 0;
}
