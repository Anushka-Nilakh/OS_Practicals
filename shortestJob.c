#include <stdio.h>
#define MAX 50

void SRTF(int n, int at[], int bt[]) {
    int rt[MAX], ct[MAX], tat[MAX], wt[MAX];
    int completed = 0, time = 0;
    float avgTAT = 0, avgWT = 0;

    int ganttProcess[MAX * 200];
    int ganttTime[MAX * 200];
    int ganttCount = 0;

    // Copy burst times into remaining times
    for (int i = 0; i < n; i++)
        rt[i] = bt[i];

    printf("\n--- Shortest Job First (Preemptive) Scheduling ---\n");

    int prevProcess = -1;

    while (completed < n) {
        int idx = -1;
        int minRT = 9999;

        // Find process with smallest remaining time among arrived ones
        for (int i = 0; i < n; i++) {
            if (at[i] <= time && rt[i] > 0 && rt[i] < minRT) {
                minRT = rt[i];
                idx = i;
            }
        }

        // If no process available, CPU is idle
        if (idx == -1) {
            // record idle if last gantt was not idle
            if (prevProcess != -2) {
                ganttProcess[ganttCount] = -2; // idle marker
                ganttTime[ganttCount] = time;
                ganttCount++;
                prevProcess = -2;
            }
            time++;
            continue;
        }

        // Record in Gantt Chart if process changes
        if (prevProcess != idx) {
            ganttProcess[ganttCount] = idx;
            ganttTime[ganttCount] = time;
            ganttCount++;
            prevProcess = idx;
        }

        // Execute process for 1 unit of time
        rt[idx]--;
        time++;

        // If process completes
        if (rt[idx] == 0) {
            completed++;
            ct[idx] = time;
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];
            avgTAT += tat[idx];
            avgWT += wt[idx];
        }
    }

    ganttTime[ganttCount] = time; // mark end time of last execution

    // --- Output Table ---
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nAverage Turnaround Time = %.2f", avgTAT / n);
    printf("\nAverage Waiting Time    = %.2f\n", avgWT / n);

    // --- Gantt Chart ---
    printf("\nGantt Chart:\n");

    for (int i = 0; i < ganttCount; i++)
        printf("------");
    printf("-\n");

    for (int i = 0; i < ganttCount; i++) {
        if (ganttProcess[i] == -2)
            printf("| ID "); // idle
        else
            printf("| P%d ", ganttProcess[i] + 1);
    }
    printf("|\n");

    for (int i = 0; i < ganttCount; i++)
        printf("------");
    printf("-\n");

    printf("%d", ganttTime[0]);
    for (int i = 1; i <= ganttCount; i++)
        printf("     %d", ganttTime[i]);
    printf("\n");
}

int main() {
    int n, at[MAX], bt[MAX];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter Arrival Time and Burst Time for each process:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
    }

    SRTF(n, at, bt);
    return 0;
}
