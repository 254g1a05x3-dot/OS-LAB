# Experiment-3
# 3)Simulate the following CPU scheduling algorithms a) FCFS b) SJF c)Priority d) Round Robin
# AIM:
To simulate and analyze different CPU scheduling algorithms including.
# Source Code:

#include <stdio.h>

struct Process {
    int pid, bt, at, priority;
    int wt, tat, ct;
};

void display(struct Process p[], int n) {
    float avgWT = 0, avgTAT = 0;

    printf("\nPID\tAT\tBT\tWT\tTAT\tCT\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        p[i].pid, p[i].at, p[i].bt,
        p[i].wt, p[i].tat, p[i].ct);

        avgWT += p[i].wt;
        avgTAT += p[i].tat;
    }

    printf("\nAverage Waiting Time = %.2f", avgWT/n);
    printf("\nAverage Turnaround Time = %.2f\n", avgTAT/n);
}

void fcfs(struct Process p[], int n) {
    struct Process a[20], temp;

    for (int i = 0; i < n; i++) a[i] = p[i];

    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++)
            if (a[i].at > a[j].at) {
                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }

    int time = 0;

    for (int i = 0; i < n; i++) {
        if (time < a[i].at) time = a[i].at;

        time += a[i].bt;
        a[i].ct = time;
        a[i].tat = time - a[i].at;
        a[i].wt = a[i].tat - a[i].bt;
    }

    printf("\nFCFS Scheduling");
    display(a, n);
}

void sjf(struct Process p[], int n) {
    struct Process a[20];

    int done[20] = {0};
    int time = 0, count = 0;

    for (int i = 0; i < n; i++) a[i] = p[i];

    while (count < n) {
        int index = -1;

        for (int i = 0; i < n; i++)
            if (!done[i] && a[i].at <= time)
                if (index == -1 || a[i].bt < a[index].bt)
                    index = i;

        if (index == -1) {
            time++;
            continue;
        }

        time += a[index].bt;
        a[index].ct = time;
        a[index].tat = time - a[index].at;
        a[index].wt = a[index].tat - a[index].bt;

        done[index] = 1;
        count++;
    }

    printf("\nSJF Scheduling");
    display(a, n);
}

void priorityScheduling(struct Process p[], int n) {
    struct Process a[20];

    int done[20] = {0};
    int time = 0, count = 0;

    for (int i = 0; i < n; i++) a[i] = p[i];

    while (count < n) {
        int index = -1;

        for (int i = 0; i < n; i++)
            if (!done[i] && a[i].at <= time)
                if (index == -1 ||
                    a[i].priority < a[index].priority)
                    index = i;

        if (index == -1) {
            time++;
            continue;
        }

        time += a[index].bt;
        a[index].ct = time;
        a[index].tat = time - a[index].at;
        a[index].wt = a[index].tat - a[index].bt;

        done[index] = 1;
        count++;
    }

    printf("\nPriority Scheduling");
    display(a, n);
}

void roundRobin(struct Process p[], int n, int q) {
    struct Process a[20];
    int remaining[20];
    int time = 0, count = 0;

    for (int i = 0; i < n; i++) {
        a[i] = p[i];
        remaining[i] = p[i].bt;
    }

    while (count < n) {
        int executed = 0;

        for (int i = 0; i < n; i++) {
            if (remaining[i] > 0 && a[i].at <= time) {
                executed = 1;

                if (remaining[i] > q) {
                    time += q;
                    remaining[i] -= q;
                } else {
                    time += remaining[i];
                    remaining[i] = 0;

                    a[i].ct = time;
                    a[i].tat = time - a[i].at;
                    a[i].wt = a[i].tat - a[i].bt;
                    count++;
                }
            }
        }

        if (!executed) time++;
    }

    printf("\nRound Robin Scheduling");
    display(a, n);
}

int main() {
    struct Process p[20];
    int n, choice, q;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    if (n <= 0 || n > 20) return 0;

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;

        printf("\nEnter Burst Time of P%d: ", i+1);
        scanf("%d", &p[i].bt);

        printf("Enter Arrival Time of P%d: ", i+1);
        scanf("%d", &p[i].at);

        printf("Enter Priority of P%d: ", i+1);
        scanf("%d", &p[i].priority);

        if (p[i].bt <= 0 || p[i].at < 0) return 0;
    }

    do {
        printf("\n--- CPU SCHEDULING ---\n");
        printf("1. FCFS\n");
        printf("2. SJF\n");
        printf("3. Priority\n");
        printf("4. Round Robin\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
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
                scanf("%d", &q);
                if (q > 0)
                    roundRobin(p, n, q);
                else
                    printf("Invalid quantum\n");
                break;

            case 5:
                printf("Exiting Program\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 5);

    return 0;
}
# Execution: 
gcc exp3.c -o exp3
./exp3
# OUTPUT:
![OUTPUT](cpu1.png)
![OUTPUT](cpu2.png)
![OUTPUT](cpu3.png)
# RESUlT:
Thus, the CPU scheduling algorithms FCFS (First Come First Serve), SJF (Shortest Job First), Priority Scheduling, and Round Robin (RR) were successfully implemented, simulated, and executed using C programming.