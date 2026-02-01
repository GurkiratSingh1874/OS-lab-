#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>

#define THREAD_COUNT 2

// Thread function
void* thread_func(void* arg) {
    int thread_id = *(int*)arg;      // thread number (1 or 2)
    pid_t pid = getpid();            // child process ID

    for (int i = 0; i < 5; i++) {
        printf("Hello from Thread %d of Child (PID: %d)\n", thread_id, pid);
        usleep(200000);              // small delay (0.2 sec)
    }

    return NULL;
}

int main() {
    pid_t pid;

    for (int i = 1; i <= 3; i++) {

        pid = fork();

        if (pid == 0) {   // Child process
            printf("\nChild %d created (PID: %d, PPID: %d)\n",
                   i, getpid(), getppid());

            pthread_t threads[THREAD_COUNT];
            int ids[THREAD_COUNT] = {1, 2};

            // Create 2 threads in each child
            for (int j = 0; j < THREAD_COUNT; j++) {
                pthread_create(&threads[j], NULL, thread_func, &ids[j]);
            }

            // Wait for threads to finish
            for (int j = 0; j < THREAD_COUNT; j++) {
                pthread_join(threads[j], NULL);
            }

            printf("Child %d (PID: %d) finished execution.\n", i, getpid());
            return 0;   // child exits after threads finish
        }
        else {
            sleep(1);   // Parent waits before next child (for clarity)
        }
    }

    // Parent waits for all children
    for (int i = 1; i <= 3; i++) {
        wait(NULL);
    }

    printf("\nParent (PID: %d) finished after all children.\n", getpid());
    return 0;
}
