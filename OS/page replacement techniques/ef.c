#include <stdio.h>

int main() {
    int block[10], process[10];
    int nb, np, i, j, freeMem = 0;

    printf("Enter number of blocks: ");
    scanf("%d", &nb);

    printf("Enter block sizes\n");
    for (i = 0; i < nb; i++)
        scanf("%d", &block[i]);

    printf("Enter number of processes: ");
    scanf("%d", &np);

    printf("Enter process sizes\n");
    for (i = 0; i < np; i++)
        scanf("%d", &process[i]);

    printf("\nProcess\tAllocated Block\n");

    for (i = 0; i < np; i++) {
        int allocated = 0;

        for (j = 0; j < nb; j++) {
            if (process[i] <= block[j]) {
                printf("%d\t%d\n", process[i], block[j]);
                block[j] = -1;        // mark used
                allocated = 1;
                break;
            }
        }

        if (!allocated)
            printf("%d\tNot Allocated\n", process[i]);
    }

    for (i = 0; i < nb; i++)
        if (block[i] != -1)
            freeMem += block[i];

    printf("\nTotal Free Memory (External Fragmentation) = %d\n", freeMem);

    return 0;
}
