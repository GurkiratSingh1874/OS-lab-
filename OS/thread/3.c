#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>

#define MAX_CONTENT 10000

// Shared buffer per child (each child has its own copy after fork)
char file_content[MAX_CONTENT];
char filename[256];
char search_word[100];

// Thread function to read file
void* read_file(void* arg) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file");
        pthread_exit(NULL);
    }

    fread(file_content, 1, MAX_CONTENT - 1, fp);
    fclose(fp);

    printf("Child (PID: %d): File '%s' read successfully.\n", getpid(), filename);
    pthread_exit(NULL);
}

// Thread function to search word
void* search_word_in_file(void* arg) {
    // wait until content is filled
    sleep(1);

    if (strstr(file_content, search_word) != NULL) {
        printf("Child (PID: %d): Word '%s' FOUND in '%s'\n", getpid(), search_word, filename);
    } else {
        printf("Child (PID: %d): Word '%s' NOT FOUND in '%s'\n", getpid(), search_word, filename);
    }

    pthread_exit(NULL);
}

int main() {
    pid_t pid;
    int i;
    char* files[2] = {"file1.txt", "file2.txt"};

    printf("Enter word to search: ");
    scanf("%s", search_word);

    for (i = 0; i < 2; i++) {
        pid = fork();

        if (pid == 0) { // Child process
            strcpy(filename, files[i]);

            pthread_t t1, t2;

            // Create 2 threads
            pthread_create(&t1, NULL, read_file, NULL);
            pthread_create(&t2, NULL, search_word_in_file, NULL);

            // Wait for threads
            pthread_join(t1, NULL);
            pthread_join(t2, NULL);

            exit(0);  // child exits after finishing
        }
    }

    // Parent waits for both children
    for (i = 0; i < 2; i++)
        wait(NULL);

    printf("Parent (PID: %d): Search completed in all files.\n", getpid());
    return 0;
}
