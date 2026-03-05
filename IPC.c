#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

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
    int total_burst = 0;

    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("\nProcess %d Arrival Time: ", p[i].pid);
        scanf("%d", &p[i].arrival);
        printf("Process %d Burst Time: ", p[i].pid);
        scanf("%d", &p[i].burst);
        total_burst += p[i].burst;
    }

    int pipefd[2];
    if(pipe(pipefd) == -1) {
        perror("Pipe failed");
        exit(1);
    }

    pid_t pid = fork();
    if(pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if(pid == 0) {
        // Child process: calculate waiting, turnaround, response
        close(pipefd[0]); // close read end
        int current_time = 0;

        for(int i = 0; i < n; i++) {
            p[i].start = current_time;
            p[i].finish = p[i].start + p[i].burst;
            p[i].turnaround = p[i].finish - p[i].arrival;
            p[i].waiting = p[i].turnaround - p[i].burst;
            p[i].response = p[i].start - p[i].arrival;

            current_time = p[i].finish;
        }

        write(pipefd[1], p, sizeof(p));
        close(pipefd[1]);
        exit(0);
    } else {
        // Parent process: read results from child
        close(pipefd[1]); // close write end
        wait(NULL); // wait for child to finish

        read(pipefd[0], p, sizeof(p));
        close(pipefd[0]);

        float total_wt = 0, total_tat = 0, total_rt = 0;
        int max_wt = 0, min_wt = 1e9;
        int max_tat = 0, min_tat = 1e9;

        for(int i = 0; i < n; i++) {
            total_wt += p[i].waiting;
            total_tat += p[i].turnaround;
            total_rt += p[i].response;

            if(p[i].waiting > max_wt) max_wt = p[i].waiting;
            if(p[i].waiting < min_wt) min_wt = p[i].waiting;
            if(p[i].turnaround > max_tat) max_tat = p[i].turnaround;
            if(p[i].turnaround < min_tat) min_tat = p[i].turnaround;
        }

        float avg_wt = total_wt / n;
        float avg_tat = total_tat / n;
        float avg_rt = total_rt / n;
        float throughput = (float)n / (p[n-1].finish);
        float cpu_util = ((float)total_burst / p[n-1].finish) * 100;

        printf("\n========== PROCESS DETAILS ==========\n");
        printf("PID\tAT\tBT\tSTART\tFINISH\tWT\tTAT\tRT\n");
        for(int i = 0; i < n; i++) {
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                   p[i].pid,
                   p[i].arrival,
                   p[i].burst,
                   p[i].start,
                   p[i].finish,
                   p[i].waiting,
                   p[i].turnaround,
                   p[i].response);
        }

        printf("\n========== AVERAGE METRICS ==========\n");
        printf("Average Waiting Time    : %.2f\n", avg_wt);
        printf("Average Turnaround Time : %.2f\n", avg_tat);
        printf("Average Response Time   : %.2f\n", avg_rt);

        printf("\nThroughput              : %.2f processes/unit time\n", throughput);
        printf("CPU Utilization         : %.2f%%\n", cpu_util);
    }

    return 0;
}
