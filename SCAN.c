#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void SCAN(int requests[], int n, int head, int disk_size, int direction) {
    int totalSeek = 0;
    int sequence[MAX + 2];
    int count = 0;

    // Add head position to the list
    sequence[count++] = head;

    // Sort the requests
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (requests[j] > requests[j + 1]) {
                int temp = requests[j];
                requests[j] = requests[j + 1];
                requests[j + 1] = temp;
            }
        }
    }

    int pos;
    for (pos = 0; pos < n; pos++) {
        if (requests[pos] >= head)
            break;
    }

    printf("\n--- SCAN Disk Scheduling ---\n");
    printf("Initial Head Position: %d\n", head);
    printf("Disk Direction: %s\n", (direction == 1) ? "Right →" : "Left ←");

    // Move in right direction
    if (direction == 1) {
        for (int i = pos; i < n; i++)
            sequence[count++] = requests[i];
        sequence[count++] = disk_size - 1;  // End of disk
        for (int i = pos - 1; i >= 0; i--)
            sequence[count++] = requests[i];
    }
    // Move in left direction
    else {
        for (int i = pos - 1; i >= 0; i--)
            sequence[count++] = requests[i];
        sequence[count++] = 0;  // Start of disk
        for (int i = pos; i < n; i++)
            sequence[count++] = requests[i];
    }

    // Calculate total seek time
    for (int i = 0; i < count - 1; i++)
        totalSeek += abs(sequence[i + 1] - sequence[i]);

    // Display results
    printf("\nOrder of servicing requests:\n");
    for (int i = 0; i < count; i++) {
        printf("%d", sequence[i]);
        if (i < count - 1) printf(" -> ");
    }

    printf("\n\nTotal Seek Time = %d", totalSeek);
    printf("\nAverage Seek Time = %.2f\n", (float)totalSeek / (count - 1));
}

int main() {
    int n, head, disk_size, direction;
    int requests[MAX];

    printf("Enter number of disk requests: ");
    scanf("%d", &n);

    printf("Enter disk request sequence:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &requests[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter total disk size: ");
    scanf("%d", &disk_size);

    printf("Enter head movement direction (1 for Right, 0 for Left): ");
    scanf("%d", &direction);

    SCAN(requests, n, head, disk_size, direction);

    return 0;
}
