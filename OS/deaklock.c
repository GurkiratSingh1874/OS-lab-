#include <stdio.h>

int main() {
    int P;
    printf("Enter number of processes: ");
    scanf("%d", &P);

    int W[10][10]; // Wait-for graph adjacency matrix
    printf("Enter Wait-For graph matrix (P x P):\n");
    for (int i = 0; i < P; i++)
        for (int j = 0; j < P; j++)
            scanf("%d", &W[i][j]);

    int visited[10] = {0}, stack[10] = {0};

    // DFS function to detect cycle
    int cycle = 0;
    for (int start = 0; start < P; start++) {
        if (!visited[start]) {
            int stack_local[10] = {0};
            int st[10], top = -1;
            st[++top] = start;

            while (top != -1) {
                int node = st[top--];

                if (!visited[node]) {
                    visited[node] = 1;
                    stack_local[node] = 1;
                }

                for (int j = 0; j < P; j++) {
                    if (W[node][j]) {
                        if (!visited[j])
                            st[++top] = j;
                        else if (stack_local[j]) {
                            cycle = 1;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (cycle)
        printf("\nDeadlock detected!\n");
    else
        printf("\nNo Deadlock.\n");

    return 0;
}
