#include <stdio.h>

struct Process {
    int id, arrival, burst, waiting, turnaround, completed;
    float responseRatio;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    for (int i = 0; i < n; i++) {
        printf("Enter arrival and burst time for P%d: ", i + 1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].id = i + 1;
        p[i].completed = 0;
    }

    int time = 0, done = 0;

    printf("\nGantt Chart: ");

    while (done < n) {
        int idx = -1;
        float maxRR = -1.0;

        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && !p[i].completed) {
                p[i].responseRatio = (float)(time - p[i].arrival + p[i].burst) / p[i].burst;
                if (p[i].responseRatio > maxRR) {
                    maxRR = p[i].responseRatio;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        printf(" | P%d", p[idx].id);
        time += p[idx].burst;
        p[idx].turnaround = time - p[idx].arrival;
        p[idx].waiting = p[idx].turnaround - p[idx].burst;
        p[idx].completed = 1;
        done++;
    }

    printf(" |\n");

    printf("\nProcess\tAT\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n", p[i].id, p[i].arrival, p[i].burst,
               p[i].waiting, p[i].turnaround);
    }

    return 0;
}

