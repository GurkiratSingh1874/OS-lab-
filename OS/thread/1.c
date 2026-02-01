#include <stdio.h>
#include <pthread.h>

#define SIZE 10   // size of the array
int arr[SIZE] = {1,2,3,4,5,6,7,8,9,10};
int sum1 = 0, sum2 = 0;   // partial sums

// Function executed by thread 1
void* sum_first_half(void* arg) {
    for (int i = 0; i < SIZE / 2; i++) {
        sum1 += arr[i];
    }
    pthread_exit(NULL);
}

// Function executed by thread 2
void* sum_second_half(void* arg) {
    for (int i = SIZE / 2; i < SIZE; i++) {
        sum2 += arr[i];
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2;
    int total_sum;

    // Create two threads
    pthread_create(&t1, NULL, sum_first_half, NULL);
    pthread_create(&t2, NULL, sum_second_half, NULL);

    // Wait for threads to complete
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // Combine results
    total_sum = sum1 + sum2;

    printf("Sum of first half = %d\n", sum1);
    printf("Sum of second half = %d\n", sum2);
    printf("Total sum = %d\n", total_sum);

    return 0;
}
