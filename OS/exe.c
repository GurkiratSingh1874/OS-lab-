//create multiple child process
//Execution using waitpid
//print execution time per core

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(){
    int n ;
    printf("Enter number of child processes to create: ");
    scanf("%d", &n);
    pid_t pids[n];
    
    for(int i=0; i<n; i++){
        pids[i] = fork();
        if(pids[i] == -1){
            printf("error in fork");
            exit(1);
        }
        if(pids[i] == 0){
            
            printf("Child Process %d with PID %d is executing.\n", i+1, getpid());
            
            sleep(1);
            exit(0);
        }
    }
    for(int i=0; i<n; i++){
        waitpid(pids[i], NULL, 0);
    }
    
    printf("All child processes have completed execution.\n");
    printf("Total execution time: seconds\n");
    return 0;

}
