#include <stdio.h>

int main() {
    int frames, pages, page[30], frame[10], faults = 0;
    printf("Enter number of frames: ");
    scanf("%d", &frames);
    printf("Enter number of pages: ");
    scanf("%d", &pages);
    printf("Enter page reference string: ");
    for (int i = 0; i < pages; i++)
        scanf("%d", &page[i]);

    for (int i = 0; i < frames; i++)
        frame[i] = -1;

    for (int i = 0; i < pages; i++) {
        int flag = 0;
        for (int j = 0; j < frames; j++) {
            if (frame[j] == page[i]) {
                flag = 1;
                break;
            }
        }
        if (flag == 0) {
            int replaceIndex = -1, farthest = i + 1;
            for (int j = 0; j < frames; j++) {
                if (frame[j] == -1) {
                    replaceIndex = j;
                    break;
                }
                int k;
                for (k = i + 1; k < pages; k++) {
                    if (frame[j] == page[k]) break;
                }
                if (k > farthest) {
                    farthest = k;
                    replaceIndex = j;
                }
            }
            if (replaceIndex == -1)
                replaceIndex = 0;

            frame[replaceIndex] = page[i];
            faults++;
        }

        printf("\nFor %d -> ", page[i]);
        for (int j = 0; j < frames; j++)
            printf("%d ", frame[j]);
    }

    printf("\nTotal Page Faults = %d\n", faults);
    return 0;
}
