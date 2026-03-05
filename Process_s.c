#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;
    int start;
    int finish;
    int waiting;
    int turnaround;
    int response;
    int completed;
};

// Mutex simulation: 0 = free, 1 = locked
int mutex = 0;

// Function to enter critical section
void enter_critical() {
    while(mutex == 1); // busy waiting
    mutex = 1;
}

// Function to leave critical section
void leave_critical() {
    mutex = 0;
}

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    int total_burst = 0;

    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nProcess %d Arrival Time: ", p[i].pid);
        scanf("%d", &p[i].arrival);
        printf("Process %d Burst Time: ", p[i].pid);
        scanf("%d", &p[i].burst);
        printf("Process %d Priority (Lower number = Higher priority): ", p[i].pid);
        scanf("%d", &p[i].priority);

        p[i].completed = 0;
        total_burst += p[i].burst;
    }

    int current_time = 0;
    int completed = 0;

    float total_wt = 0, total_tat = 0, total_rt = 0;
    int max_wt = 0, min_wt = 1e9;
    int max_tat = 0, min_tat = 1e9;
    int worst_latency = 0;

    while(completed < n) {
        int idx = -1;
        int highest_priority = 1e9;

        for(int i = 0; i < n; i++) {
            if(p[i].arrival <= current_time && p[i].completed == 0) {
                if(p[i].priority < highest_priority) {
                    highest_priority = p[i].priority;
                    idx = i;
                }
            }
        }

        if(idx != -1) {
            // Enter critical section (simulate synchronization)
            enter_critical();

            p[idx].start = current_time;
            p[idx].finish = p[idx].start + p[idx].burst;
            p[idx].turnaround = p[idx].finish - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            p[idx].response = p[idx].start - p[idx].arrival;

            total_wt += p[idx].waiting;
            total_tat += p[idx].turnaround;
            total_rt += p[idx].response;

            if(p[idx].waiting > max_wt) max_wt = p[idx].waiting;
            if(p[idx].waiting < min_wt) min_wt = p[idx].waiting;
            if(p[idx].turnaround > max_tat) max_tat = p[idx].turnaround;
            if(p[idx].turnaround < min_tat) min_tat = p[idx].turnaround;
            if(p[idx].waiting > worst_latency) worst_latency = p[idx].waiting;

            current_time = p[idx].finish;
            p[idx].completed = 1;
            completed++;

            // Leave critical section
            leave_critical();
        } else {
            current_time++;
        }
    }

    float avg_wt = total_wt / n;
    float avg_tat = total_tat / n;
    float avg_rt = total_rt / n;
    float throughput = (float)n / current_time;
    float cpu_util = ((float)total_burst / current_time) * 100;

    printf("\n========== PROCESS DETAILS ==========\n");
    printf("PID\tAT\tBT\tPR\tSTART\tFINISH\tWT\tTAT\tRT\n");

    for(int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].arrival,
               p[i].burst,
               p[i].priority,
               p[i].start,
               p[i].finish,
               p[i].waiting,
               p[i].turnaround,
               p[i].response);
    }

    printf("\n========== AVERAGE METRICS ==========\n");
    printf("Average Waiting Time     : %.2f\n", avg_wt);
    printf("Average Turnaround Time  : %.2f\n", avg_tat);
    printf("Average Response Time    : %.2f\n", avg_rt);

    printf("\n========== MAXIMUM/MINIMUM METRICS ==========\n");
    printf("Maximum Waiting Time     : %d\n", max_wt);
    printf("Minimum Waiting Time     : %d\n", min_wt);
    printf("Maximum Turnaround Time  : %d\n", max_tat);
    printf("Minimum Turnaround Time  : %d\n", min_tat);
    printf("Throughput               : %.2f processes/unit time\n", throughput);
    printf("CPU Utilization          : %.2f%%\n", cpu_util);

    printf("\n========== REAL TIME EXECUTION METRICS ==========\n");
    printf("Average Process Latency  : %.2f\n", avg_wt);
    printf("Worst-Case Latency       : %d\n", worst_latency);

    return 0;
}
