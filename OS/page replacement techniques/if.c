#include <stdio.h>

int main() {
    int block[10], process[10];
    int nb, np, i, j, waste = 0;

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

    printf("\nProcess\tBlock\tInternal Fragmentation\n");

    for (i = 0; i < np; i++) {
        for (j = 0; j < nb; j++) {
            if (process[i] <= block[j]) {
                printf("%d\t%d\t%d\n", process[i], block[j], block[j] - process[i]);
                waste += block[j] - process[i];
                block[j] = -1;  // mark used
                break;
            }
        }

        if (j == nb)
            printf("%d\tNot allocated\t-\n", process[i]);
    }

    printf("\nTotal Internal Fragmentation = %d\n", waste);
    return 0;
}
