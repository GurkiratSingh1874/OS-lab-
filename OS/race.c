#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define USERS 5
#define ITEMS 1000

int cart_items = 0;
int lock2 = 0;
int cas_lock2 = 0;

int test_and_set2(int *target) {
    int old = *target;
    *target = 1;
    return old;
}

int compare_and_swap2(int *target, int expected, int new_val) {
    int old = *target;
    if (old == expected)
        *target = new_val;
    return old;
}

void* add_items_tas(void* arg) {
    for (int i = 0; i < ITEMS; i++) {
        while (test_and_set2(&lock2));
        cart_items++;
        lock2 = 0;
    }
    return NULL;
}

void* add_items_cas(void* arg) {
    for (int i = 0; i < ITEMS; i++) {
        while (compare_and_swap2(&cas_lock2, 0, 1) != 0);
        cart_items++;
        cas_lock2 = 0;
    }
    return NULL;
}

int main() {
    pthread_t th[USERS];

    // Test-and-Set
    cart_items = 0;
    for (int i = 0; i < USERS; i++)
        pthread_create(&th[i], NULL, add_items_tas, NULL);

    for (int i = 0; i < USERS; i++)
        pthread_join(th[i], NULL);

    printf("Final Cart Items with Test-and-Set = %d (Expected: %d)\n",
           cart_items, USERS * ITEMS);

    // Compare-and-Swap
    cart_items = 0;
    for (int i = 0; i < USERS; i++)
        pthread_create(&th[i], NULL, add_items_cas, NULL);

    for (int i = 0; i < USERS; i++)
        pthread_join(th[i], NULL);

    printf("Final Cart Items with Compare-and-Swap = %d (Expected: %d)\n",
           cart_items, USERS * ITEMS);

    return 0;
}
