#include <stdio.h>
#define MAX 50

void RoundRobin(int n, int at[], int bt[], int tq) {
    int rt[MAX], ct[MAX], tat[MAX], wt[MAX];
    int queue[MAX * 2], front = 0, rear = 0;
    int visited[MAX] = {0};
    int time = 0, completed = 0;
    float avgTAT = 0, avgWT = 0;

    int ganttProcess[MAX * 200];
    int ganttTime[MAX * 200];
    int ganttCount = 0;

    for (int i = 0; i < n; i++)
        rt[i] = bt[i];

    printf("\n--- Round Robin Scheduling (Different Arrival Times) ---\n");

    // Find first process to arrive
    int first = -1;
    for (int i = 0; i < n; i++) {
        if (first == -1 || at[i] < at[first])
            first = i;
    }

    time = at[first];
    queue[rear++] = first;
    visited[first] = 1;

    while (completed < n) {
        if (front == rear) { // If queue is empty
            // CPU is idle
            ganttProcess[ganttCount] = -1; // idle indicator
            time++;
            ganttTime[ganttCount + 1] = time;
            ganttCount++;

            // Add next arriving process
            for (int i = 0; i < n; i++) {
                if (!visited[i] && at[i] <= time) {
                    queue[rear++] = i;
                    visited[i] = 1;
                }
            }
            continue;
        }

        int idx = queue[front++];

        // Record process start in Gantt Chart
        ganttProcess[ganttCount] = idx;
        ganttTime[ganttCount] = time;
        ganttCount++;

        if (rt[idx] > tq) {
            time += tq;
            rt[idx] -= tq;
        } else {
            time += rt[idx];
            rt[idx] = 0;
            completed++;
            ct[idx] = time;
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];
            avgTAT += tat[idx];
            avgWT += wt[idx];
        }

        ganttTime[ganttCount] = time;

        // Add all newly arrived processes
        for (int i = 0; i < n; i++) {
            if (!visited[i] && at[i] <= time) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        // If process still has burst left, requeue it
        if (rt[idx] > 0)
            queue[rear++] = idx;
    }

    // --- Results Table ---
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nAverage Turnaround Time = %.2f", avgTAT / n);
    printf("\nAverage Waiting Time    = %.2f\n", avgWT / n);

    // --- Gantt Chart ---
    printf("\nGantt Chart:\n");

    // Top border
    for (int i = 0; i < ganttCount; i++)
        printf("------");
    printf("-\n");

    // Process sequence
    for (int i = 0; i < ganttCount; i++) {
        if (ganttProcess[i] == -1)
            printf("| ID "); // ID for idle
        else
            printf("| P%d ", ganttProcess[i] + 1);
    }
    printf("|\n");

    // Bottom border
    for (int i = 0; i < ganttCount; i++)
        printf("------");
    printf("-\n");

    // Time labels
    printf("%d", ganttTime[0]);
    for (int i = 1; i <= ganttCount; i++)
        printf("     %d", ganttTime[i]);
    printf("\n");
}

int main() {
    int n, tq;
    int at[MAX], bt[MAX];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter Arrival Time and Burst Time for each process:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    RoundRobin(n, at, bt, tq);
    return 0;
}
