
#include <stdio.h>

struct Process {
    int pid, bt, at, priority;
    int wt, tat, ct, rt;
};

void calculateAverage(struct Process p[], int n) {
    float totalWT = 0, totalTAT = 0;

    printf("\nPID\tAT\tBT\tWT\tTAT\tCT\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt,
               p[i].wt, p[i].tat, p[i].ct);

        totalWT += p[i].wt;
        totalTAT += p[i].tat;
    }

    printf("\nAverage Waiting Time = %.2f",
           totalWT / n);
    printf("\nAverage Turnaround Time = %.2f\n",
           totalTAT / n);
}

void sortByArrival(struct Process p[], int n) {
    struct Process temp;

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].at > p[j].at) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
}

void fcfs(struct Process p[], int n) {
    struct Process a[20];

    for (int i = 0; i < n; i++)
        a[i] = p[i];

    sortByArrival(a, n);

    int time = 0;

    for (int i = 0; i < n; i++) {
        if (time < a[i].at)
            time = a[i].at;

        time += a[i].bt;
        a[i].ct = time;
        a[i].tat = a[i].ct - a[i].at;
        a[i].wt = a[i].tat - a[i].bt;
    }

    printf("\nFCFS Scheduling");
    calculateAverage(a, n);
}

void sjf(struct Process p[], int n) {
    struct Process a[20], temp;

    for (int i = 0; i < n; i++)
        a[i] = p[i];

    int done[20] = {0};
    int time = 0, completed = 0;

    while (completed < n) {
        int index = -1;

        for (int i = 0; i < n; i++) {
            if (!done[i] && a[i].at <= time) {
                if (index == -1 ||
                    a[i].bt < a[index].bt)
                    index = i;
            }
        }

        if (index == -1) {
            time++;
            continue;
        }

        time += a[index].bt;
        a[index].ct = time;
        a[index].tat = time - a[index].at;
        a[index].wt = a[index].tat - a[index].bt;

        done[index] = 1;
        completed++;
    }

    printf("\nSJF Scheduling");
    calculateAverage(a, n);
}

void priorityScheduling(struct Process p[], int n) {
    struct Process a[20];

    for (int i = 0; i < n; i++)
        a[i] = p[i];

    int done[20] = {0};
    int time = 0, completed = 0;

    while (completed < n) {
        int index = -1;

        for (int i = 0; i < n; i++) {
            if (!done[i] && a[i].at <= time) {
                if (index == -1 ||
                    a[i].priority < a[index].priority)
                    index = i;
            }
        }

        if (index == -1) {
            time++;
            continue;
        }

        time += a[index].bt;
        a[index].ct = time;
        a[index].tat = time - a[index].at;
        a[index].wt = a[index].tat - a[index].bt;

        done[index] = 1;
        completed++;
    }

    printf("\nPriority Scheduling");
    calculateAverage(a, n);
}

void roundRobin(struct Process p[], int n, int quantum) {
    struct Process a[20];

    int remaining[20];
    int time = 0, completed = 0;

    for (int i = 0; i < n; i++) {
        a[i] = p[i];
        remaining[i] = p[i].bt;
    }

    while (completed < n) {
        int executed = 0;

        for (int i = 0; i < n; i++) {
            if (remaining[i] > 0 && a[i].at <= time) {
                executed = 1;

                if (remaining[i] > quantum) {
                    time += quantum;
                    remaining[i] -= quantum;
                } else {
                    time += remaining[i];
                    remaining[i] = 0;

                    a[i].ct = time;
                    a[i].tat = time - a[i].at;
                    a[i].wt = a[i].tat - a[i].bt;

                    completed++;
                }
            }
        }

        if (!executed)
            time++;
    }

    printf("\nRound Robin Scheduling");
    calculateAverage(a, n);
}

int main() {
    struct Process p[20];
    int n, choice, quantum;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    if (n <= 0 || n > 20) {
        printf("Invalid number of processes\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;

        printf("\nEnter Burst Time of P%d: ", i + 1);
        scanf("%d", &p[i].bt);

        printf("Enter Arrival Time of P%d: ", i + 1);
        scanf("%d", &p[i].at);

        printf("Enter Priority of P%d: ", i + 1);
        scanf("%d", &p[i].priority);

        if (p[i].bt <= 0 || p[i].at < 0) {
            printf("Invalid process data\n");
            return 0;
        }
    }

    do {
        printf("\n----- CPU SCHEDULING -----\n");
        printf("1. FCFS\n");
        printf("2. SJF\n");
        printf("3. Priority Scheduling\n");
        printf("4. Round Robin\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                fcfs(p, n);
                break;

            case 2:
                sjf(p, n);
                break;

            case 3:
                priorityScheduling(p, n);
                break;

            case 4:
                printf("Enter Time Quantum: ");
                scanf("%d", &quantum);

                if (quantum <= 0) {
                    printf("Invalid time quantum\n");
                    break;
                }

                roundRobin(p, n, quantum);
                break;

            case 5:
                printf("Exiting Program\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while (choice != 5);

    return 0;
}
