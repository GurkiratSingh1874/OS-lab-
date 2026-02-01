#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define CHAIRS 3

sem_t customers;
sem_t barber;
sem_t mutex;

int waiting = 0;

void* barber_thread(void* arg) {
    while (1) {
        sem_wait(&customers); // wait for customer
        sem_wait(&mutex);      
        waiting--;
        printf("Barber is cutting hair... Customers waiting: %d\n", waiting);
        sem_post(&barber);     // signal barber is ready
        sem_post(&mutex);
        sleep(2);              // time to cut hair
    }
}

void* customer_thread(void* arg) {
    int id = *(int*)arg;

    sem_wait(&mutex);
    if (waiting < CHAIRS) {
        waiting++;
        printf("Customer %d is waiting. Waiting chairs: %d\n", id, waiting);
        sem_post(&customers); // notify barber
        sem_post(&mutex);
        sem_wait(&barber);    // wait for barber
        printf("Customer %d is getting a haircut.\n", id);
    } else {
        printf("Customer %d left (no chairs available).\n", id);
        sem_post(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t barber_t, cust_t[10];
    int id[10];

    sem_init(&customers, 0, 0);
    sem_init(&barber, 0, 0);
    sem_init(&mutex, 0, 1);

    pthread_create(&barber_t, NULL, barber_thread, NULL);

    for (int i = 0; i < 10; i++) {
        id[i] = i;
        sleep(1);
        pthread_create(&cust_t[i], NULL, customer_thread, &id[i]);
    }

    pthread_join(barber_t, NULL);
    for (int i = 0; i < 10; i++)
        pthread_join(cust_t[i], NULL);

    return 0;
}
