#include <stdio.h>

int main() {
    int n, m;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int alloc[10][10], max[10][10], avail[10];
    int need[10][10], f[10] = {0}, ans[10], ind = 0;

    printf("Enter Allocation Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    printf("Enter Max Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    printf("Enter Available Resources:\n");
    for (int j = 0; j < m; j++)
        scanf("%d", &avail[j]);

    // Calculate Need Matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    int count = 0;
    while (count < n) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (f[i] == 0) {
                int flag = 0;
                for (int j = 0; j < m; j++) {
                    if (need[i][j] > avail[j]) {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0) {
                    for (int j = 0; j < m; j++)
                        avail[j] += alloc[i][j];

                    ans[ind++] = i;
                    f[i] = 1;
                    found = 1;
                    count++;
                }
            }
        }
        if (!found) {
            printf("\nSystem is NOT in safe state.\n");
            return 0;
        }
    }

    // Safe sequence
    printf("\nSystem is in SAFE state.\nSafe sequence: ");
    for (int i = 0; i < n; i++)
        printf("P%d ", ans[i]);

    printf("\n");
    return 0;
}
