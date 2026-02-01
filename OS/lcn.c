#include <stdio.h>

struct Process {
    int id, burst, remaining, completed, waiting, turnaround;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    for (int i = 0; i < n; i++) {
        printf("Enter burst time for P%d: ", i + 1);
        scanf("%d", &p[i].burst);
        p[i].id = i + 1;
        p[i].remaining = p[i].burst;
        p[i].completed = 0;
    }

    int time = 0, done = 0;

    while (done < n) {
        int idx = -1, minCompleted = 99999;
  
        for (int i = 0; i < n; i++) {
            if (!p[i].completed) {
                int completedPart = p[i].burst - p[i].remaining;
                if (completedPart < minCompleted) {
                    minCompleted = completedPart;
                    idx = i;
                }
            }
        }

        p[idx].remaining--;
        time++;

        if (p[idx].remaining == 0) {
            p[idx].completed = 1;
            done++;
            p[idx].turnaround = time;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
        }
    }

    printf("\nProcess\tBurst\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", p[i].id, p[i].burst, p[i].waiting, p[i].turnaround);
    }

    return 0;
}
