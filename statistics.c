#include "statistics.h"
#include "utils.h"

/*=========================================================
    Calculate Statistics
=========================================================*/
void calculateStatistics(
    const Process processes[],
    int n,
    Statistics *stats)
{
    int i;

    int totalWaiting = 0;
    int totalTurnaround = 0;
    int totalResponse = 0;

    int totalBurst = totalBurstTime(processes, n);

    int earliest = earliestArrival(processes, n);

    int latest = latestCompletion(processes, n);

    int totalExecution = latest - earliest;

    if (totalExecution <= 0)
        totalExecution = 1;

    int idle = totalExecution - totalBurst;

    if (idle < 0)
        idle = 0;

    for (i = 0; i < n; i++)
    {
        totalWaiting += processes[i].waitingTime;

        totalTurnaround += processes[i].turnaroundTime;

        totalResponse += processes[i].responseTime;
    }

    stats->avgWaitingTime =
        (double)totalWaiting / n;

    stats->avgTurnaroundTime =
        (double)totalTurnaround / n;

    stats->avgResponseTime =
        (double)totalResponse / n;

    stats->totalBurstTime = totalBurst;

    stats->totalIdleTime = idle;

    stats->totalExecutionTime = totalExecution;

    /* ---------- CPU Utilization ---------- */

    stats->cpuUtilization =
        ((double)totalBurst /
         totalExecution) *
        100.0;

    /* ---------- Throughput ---------- */

    stats->throughput =
        (double)n /
        totalExecution;
}

/*=========================================================
    Print Statistics
=========================================================*/
void printStatistics(
    const Statistics *stats)
{
    printf("\n");

    printf("Average Waiting Time    : %.2f\n",
           stats->avgWaitingTime);

    printf("Average Turnaround Time : %.2f\n",
           stats->avgTurnaroundTime);

    printf("Average Response Time   : %.2f\n",
           stats->avgResponseTime);

    printf("CPU Utilization         : %.2f %%\n",
           stats->cpuUtilization);

    printf("Throughput              : %.2f Process/unit time\n",
           stats->throughput);

    printf("CPU Idle Time           : %d\n",
           stats->totalIdleTime);

    printf("CPU Busy Time           : %d\n",
           stats->totalBurstTime);

    printf("Total Execution Time    : %d\n",
           stats->totalExecutionTime);
}

/*=========================================================
    Final Report
=========================================================*/
void printFinalReport(
    const char *algorithmName,
    int processCount,
    const Statistics *stats)
{
    printf("\n");

    printf("=====================================================\n");
    printf("               Simulation Finished\n");
    printf("=====================================================\n");

    printf("Algorithm              : %s\n",
           algorithmName);

    printf("Processes              : %d\n",
           processCount);

    printf("---------------------------------------------\n");

    printf("Average Waiting Time   : %.2f\n",
           stats->avgWaitingTime);

    printf("Average Turnaround     : %.2f\n",
           stats->avgTurnaroundTime);

    printf("Average Response       : %.2f\n",
           stats->avgResponseTime);

    printf("CPU Utilization        : %.2f %%\n",
           stats->cpuUtilization);

    printf("CPU Busy Time          : %d\n",
           stats->totalBurstTime);

    printf("CPU Idle Time          : %d\n",
           stats->totalIdleTime);

    printf("Throughput             : %.2f Process/unit time\n",
           stats->throughput);

    printf("=====================================================\n");
}