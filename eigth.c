#include <stdio.h>

struct Process {
    int id;  // Process ID
    int at;  // Arrival Time
    int bt;  // Burst Time
    int ct;  // Completion Time
    int tat; // Turnaround Time
    int wt;  // Waiting Time
};

// Function to sort processes by arrival time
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

// Function to calculate completion time, turnaround time, and waiting time
void calculateTimes(struct Process p[], int n) {
    int currentTime = 0; // Keeps track of CPU execution time

    for (int i = 0; i < n; i++) {
        // If the process arrives after the current time, CPU stays idle
        if (currentTime < p[i].at) {
            currentTime = p[i].at;
        }

        p[i].ct = currentTime + p[i].bt; // Completion Time
        p[i].tat = p[i].ct - p[i].at;    // Turnaround Time
        p[i].wt = p[i].tat - p[i].bt;    // Waiting Time

        currentTime = p[i].ct; // Move current time forward
    }
}

// Function to display the process details
void display(struct Process p[], int n) {
    printf("\nID | Arrival Time | Burst Time | Completion Time | Turnaround Time | Waiting Time\n");
    for (int i = 0; i < n; i++) {
        printf(" P%d |     %d      |     %d     |       %d        |        %d        |      %d\n", 
            p[i].id, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }
}

int main() {
    int n;

    // Input number of processes
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    // Input process details (ID, Arrival Time, and Burst Time)
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("\nEnter arrival time and burst time for Process %d:\n", p[i].id);
        printf("Arrival Time: ");
        scanf("%d", &p[i].at);
        printf("Burst Time: ");
        scanf("%d", &p[i].bt);
    }

    // Sort processes by arrival time
    sortByArrival(p, n);

    // Calculate completion time, turnaround time, and waiting time
    calculateTimes(p, n);

    // Display the process details
    display(p, n);

    return 0;
}
