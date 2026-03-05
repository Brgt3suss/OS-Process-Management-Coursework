#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Process {
    int pid;
    int arrival;
    int burst;
    int start;
    int finish;
    int waiting;
    int turnaround;
    int response;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    int i, j, total_burst = 0;

    for(i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nProcess %d Arrival Time: ", p[i].pid);
        scanf("%d", &p[i].arrival);
        printf("Process %d Burst Time: ", p[i].pid);
        scanf("%d", &p[i].burst);
        total_burst += p[i].burst;
    }

    // Sort processes by burst time (SJF)
    for(i = 0; i < n-1; i++) {
        for(j = i+1; j < n; j++) {
            if(p[i].burst > p[j].burst) {
                struct Process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    int current_time = 0;
    float total_wt = 0, total_tat = 0, total_rt = 0;
    int max_wt = 0, min_wt = 1e9, max_tat = 0, min_tat = 1e9, worst_latency = 0;
    clock_t start_time = clock();

    for(i = 0; i < n; i++) {
        if(current_time < p[i].arrival)
            current_time = p[i].arrival;
        p[i].start = current_time;
        p[i].waiting = current_time - p[i].arrival;
        p[i].response = p[i].waiting;
        current_time += p[i].burst;
        p[i].finish = current_time;
        p[i].turnaround = p[i].finish - p[i].arrival;

        total_wt += p[i].waiting;
        total_tat += p[i].turnaround;
        total_rt += p[i].response;

        if(p[i].waiting > max_wt) max_wt = p[i].waiting;
        if(p[i].waiting < min_wt) min_wt = p[i].waiting;
        if(p[i].turnaround > max_tat) max_tat = p[i].turnaround;
        if(p[i].turnaround < min_tat) min_tat = p[i].turnaround;
        if(p[i].waiting > worst_latency) worst_latency = p[i].waiting;
    }

    clock_t end_time = clock();
    double exec_time = (double)(end_time - start_time)/CLOCKS_PER_SEC;
    float avg_wt = total_wt/n;
    float avg_tat = total_tat/n;
    float avg_rt = total_rt/n;
    float throughput = (float)n / current_time;
    float cpu_util = (float)total_burst / current_time * 100;
    double scheduling_latency = exec_time - ((double)total_burst/ CLOCKS_PER_SEC);

    printf("\n========== PROCESS DETAILS ==========\n");
    printf("PID\tAT\tBT\tSTART\tFINISH\tWT\tTAT\tRT\n");
    for(i = 0; i < n; i++)
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            p[i].pid, p[i].arrival, p[i].burst,
            p[i].start, p[i].finish,
            p[i].waiting, p[i].turnaround, p[i].response);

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
    printf("Program Execution Time   : %.6f seconds\n", exec_time);
    printf("Scheduling Latency       : %.6f seconds\n", scheduling_latency);
    printf("Average Process Latency  : %.2f\n", avg_wt);
    printf("Worst-Case Latency       : %d\n", worst_latency);

    return 0;
}
