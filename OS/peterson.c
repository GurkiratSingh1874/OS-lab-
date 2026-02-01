#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int turn;                
int flag[2] = {0, 0};     
int shared_counter = 0;   


void simulate_work() {
    sleep(1);
}

void* process(void* arg) {
    int i;
    int id = *(int*)arg;
    int other = 1 - id;

    for (i = 0; i < 5; i++) {
       
        flag[id] = 1;       
        turn = other;       
        while (flag[other] && turn == other);  

        printf("Process %d entering critical section\n", id);
        shared_counter++;
        simulate_work();
        printf("Process %d leaving critical section\n", id);

        
        flag[id] = 0;

    
        simulate_work();
    }

    return NULL;
}

int main() {
    pthread_t t1, t2;
    int id0 = 0, id1 = 1;

    pthread_create(&t1, NULL, process, &id0);
    pthread_create(&t2, NULL, process, &id1);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("\nFinal value of shared counter = %d\n", shared_counter);

    return 0;
}
