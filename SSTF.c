#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void SSTF(int requests[], int n, int head) {
    int completed[MAX] = {0};  // To track which requests are completed
    int totalSeek = 0;
    int current = head;
    int sequence[MAX];          // To store the order of service
    int count = 0;

    printf("\n--- Shortest Seek Time First (SSTF) Disk Scheduling ---\n");
    printf("Initial Head Position: %d\n", head);

    while (count < n) {
        int minDist = 9999;
        int index = -1;

        // Find request with minimum distance from current head
        for (int i = 0; i < n; i++) {
            if (!completed[i]) {
                int dist = abs(current - requests[i]);
                if (dist < minDist) {
                    minDist = dist;
                    index = i;
                }
            }
        }

        // Move head to that request
        totalSeek += abs(current - requests[index]);
        current = requests[index];
        completed[index] = 1;
        sequence[count++] = current;
    }

    // Display order of servicing
    printf("\nOrder of servicing requests:\n");
    printf("%d", head);
    for (int i = 0; i < n; i++) {
        printf(" -> %d", sequence[i]);
    }

    printf("\n\nTotal Seek Time = %d", totalSeek);
    printf("\nAverage Seek Time = %.2f\n", (float)totalSeek / n);
}

int main() {
    int n, head;
    int requests[MAX];

    printf("Enter number of disk requests: ");
    scanf("%d", &n);

    printf("Enter disk request sequence:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &requests[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    SSTF(requests, n, head);

    return 0;
}
