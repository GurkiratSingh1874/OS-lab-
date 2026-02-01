#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int flag[2] = {0, 0};   
int turn = 0;           

void *process(void *arg) {
    int id = *(int *)arg;
    int other = 1 - id;

    for (int i = 0; i < 5; i++) {
       
        flag[id] = 1;
        while (flag[other]) {
            if (turn == other) {
                flag[id] = 0;      
                while (turn == other);  
                flag[id] = 1;       
            }
        }

    
        printf("Process %d is in critical section\n", id);
        sleep(1);

        turn = other;       
        flag[id] = 0;
       
        printf("Process %d is in remainder section\n", id);
        sleep(1);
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

    return 0;
}
