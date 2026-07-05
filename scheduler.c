#include "scheduler.h"
#include "utils.h"
#include "gantt.h"
#include "statistics.h"

#include <string.h>

/* ===========================================================
   PRIVATE HELPER FUNCTIONS
   ===========================================================*/

/*
    Add a new entry to the Gantt Chart.

    If the last entry belongs to the same process,
    simply extend its ending time.
*/
static void addGanttEntry(
    GanttEntry gantt[],
    int *count,
    int pid,
    int start,
    int end)
{
    if (*count > 0)
    {
        if (gantt[*count - 1].pid == pid)
        {
            gantt[*count - 1].end = end;
            return;
        }
    }

    gantt[*count].pid = pid;
    gantt[*count].start = start;
    gantt[*count].end = end;

    (*count)++;
}

/*
    Finish one process and calculate all statistics.
*/
static void finishProcess(Process *p, int currentTime)
{
    p->completionTime = currentTime;

    p->turnaroundTime =
        p->completionTime -
        p->arrivalTime;

    p->waitingTime =
        p->turnaroundTime -
        p->burstTime;

    p->finished = true;
}

/*
    Find next arrival time among unfinished processes.
*/
static int nextArrival(
    Process p[],
    int n)
{
    int t = INT_MAX;

    for (int i = 0; i < n; i++)
    {
        if (!p[i].finished &&
            p[i].arrivalTime < t)
        {
            t = p[i].arrivalTime;
        }
    }

    return t;
}

/* ===========================================================
   FCFS
   ===========================================================

Algorithm:
    First Come First Served

Complexity:
    Time : O(n log n)
    Space: O(n)

===========================================================*/

void runFcfsSimulation(
    const Process input[],
    int n,
    Process output[],
    Statistics *stats,
    GanttEntry gantt[],
    int *ganttCount)
{
    copyProcesses(output, input, n);

    resetProcesses(output, n);

    sortByArrival(output, n);

    *ganttCount = 0;

    int currentTime = 0;

    int idleTime = 0;

    int totalBurst = 0;

    for (int i = 0; i < n; i++)
        totalBurst += output[i].burstTime;

    for (int i = 0; i < n; i++)
    {
        if (currentTime < output[i].arrivalTime)
        {
            addGanttEntry(
                gantt,
                ganttCount,
                0,
                currentTime,
                output[i].arrivalTime);

            idleTime +=
                output[i].arrivalTime -
                currentTime;

            currentTime =
                output[i].arrivalTime;
        }

        output[i].startTime =
            currentTime;

        output[i].responseTime =
            currentTime -
            output[i].arrivalTime;

        addGanttEntry(
            gantt,
            ganttCount,
            output[i].id,
            currentTime,
            currentTime +
                output[i].burstTime);

        currentTime +=
            output[i].burstTime;

        finishProcess(
            &output[i],
            currentTime);
    }

    calculateStatistics(
        output,
        n,
        stats);

    stats->totalBurstTime =
        totalBurst;

    stats->totalIdleTime =
        idleTime;

    stats->totalExecutionTime =
        currentTime;

    stats->cpuUtilization =
        ((double)totalBurst /
         currentTime) *
        100.0;

    stats->throughput =
        (double)n /
        currentTime;
}

/* ===========================================================
   WRAPPER
===========================================================*/

void fcfs(Process p[], int n)
{
    Process result[MAX_PROCESSES];

    Statistics stats;

    GanttEntry gantt[MAX_GANTT_ENTRIES];

    int ganttCount;

    runFcfsSimulation(
        p,
        n,
        result,
        &stats,
        gantt,
        &ganttCount);

    printf("\n=========================================\n");
    printf("FCFS Scheduling\n");
    printf("=========================================\n");

    printTable(result, n);

    printStatistics(&stats);

    printGanttChart(
        gantt,
        ganttCount);
        
}
/* ===========================================================
                    SJF (NON PREEMPTIVE)
===========================================================

Algorithm:
    Shortest Job First

Time Complexity:
    O(n²)

Space Complexity:
    O(n)

Advantages:
    • Low average waiting time
    • Simple implementation

Disadvantages:
    • Possible starvation
    • Burst time must be known

===========================================================*/

void runSjfSimulation(
    const Process input[],
    int n,
    Process output[],
    Statistics *stats,
    GanttEntry gantt[],
    int *ganttCount)
{
    copyProcesses(output, input, n);

    resetProcesses(output, n);

    *ganttCount = 0;

    int completed = 0;

    int currentTime = 0;

    int idleTime = 0;

    int totalBurst = 0;

    for (int i = 0; i < n; i++)
        totalBurst += output[i].burstTime;

    while (completed < n)
    {
        int selected = -1;

        int shortest = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (output[i].finished)
                continue;

            if (output[i].arrivalTime > currentTime)
                continue;

            if (output[i].burstTime < shortest)
            {
                shortest = output[i].burstTime;
                selected = i;
            }
            else if (output[i].burstTime == shortest)
            {
                if (output[i].arrivalTime <
                    output[selected].arrivalTime)
                {
                    selected = i;
                }
                else if (output[i].arrivalTime ==
                             output[selected].arrivalTime &&
                         output[i].id <
                             output[selected].id)
                {
                    selected = i;
                }
            }
        }

        if (selected == -1)
        {
            int next = nextArrival(output, n);

            addGanttEntry(
                gantt,
                ganttCount,
                0,
                currentTime,
                next);

            idleTime += next - currentTime;

            currentTime = next;

            continue;
        }

        output[selected].startTime = currentTime;

        output[selected].responseTime =
            currentTime -
            output[selected].arrivalTime;

        addGanttEntry(
            gantt,
            ganttCount,
            output[selected].id,
            currentTime,
            currentTime +
                output[selected].burstTime);

        currentTime += output[selected].burstTime;

        finishProcess(
            &output[selected],
            currentTime);

        completed++;
    }

    calculateStatistics(
        output,
        n,
        stats);

    stats->totalBurstTime = totalBurst;
    stats->totalIdleTime = idleTime;
    stats->totalExecutionTime = currentTime;

    stats->cpuUtilization =
        ((double)totalBurst /
         currentTime) *
        100.0;

    stats->throughput =
        (double)n /
        currentTime;
}

/* ===========================================================
                    SJF WRAPPER
===========================================================*/

void sjf(Process p[], int n)
{
    Process result[MAX_PROCESSES];

    Statistics stats;

    GanttEntry gantt[MAX_GANTT_ENTRIES];

    int ganttCount;

    runSjfSimulation(
        p,
        n,
        result,
        &stats,
        gantt,
        &ganttCount);

    printf("\n=========================================\n");
    printf("SJF Scheduling\n");
    printf("=========================================\n");

    printTable(result, n);

    printStatistics(&stats);

    printGanttChart(
        gantt,
        ganttCount);
}
/* ===========================================================
                    SRTF (PREEMPTIVE)
===========================================================

Algorithm:
    Shortest Remaining Time First

Time Complexity:
    O(n²)

Space Complexity:
    O(n)

Advantages:
    • Minimum average waiting time
    • Excellent response time

Disadvantages:
    • High context switching
    • Starvation possible

===========================================================*/

void runSrtfSimulation(
    const Process input[],
    int n,
    Process output[],
    Statistics *stats,
    GanttEntry gantt[],
    int *ganttCount)
{
    copyProcesses(output, input, n);

    resetProcesses(output, n);

    *ganttCount = 0;

    int completed = 0;

    int currentTime = 0;

    int idleTime = 0;

    int totalBurst = 0;

    int lastPID = -1;

    for (int i = 0; i < n; i++)
        totalBurst += output[i].burstTime;

    while (completed < n)
    {
        int selected = -1;

        int shortest = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (output[i].finished)
                continue;

            if (output[i].arrivalTime > currentTime)
                continue;

            if (output[i].remainingTime < shortest)
            {
                shortest = output[i].remainingTime;
                selected = i;
            }
            else if (output[i].remainingTime == shortest)
            {
                if (output[i].arrivalTime <
                    output[selected].arrivalTime)
                {
                    selected = i;
                }
                else if (output[i].arrivalTime ==
                             output[selected].arrivalTime &&
                         output[i].id <
                             output[selected].id)
                {
                    selected = i;
                }
            }
        }

        if (selected == -1)
        {
            if (lastPID != 0)
            {
                addGanttEntry(
                    gantt,
                    ganttCount,
                    0,
                    currentTime,
                    currentTime + 1);

                lastPID = 0;
            }
            else
            {
                gantt[*ganttCount - 1].end++;
            }

            idleTime++;
            currentTime++;

            continue;
        }

        if (output[selected].startTime == -1)
        {
            output[selected].startTime =
                currentTime;

            output[selected].responseTime =
                currentTime -
                output[selected].arrivalTime;
        }

        if (lastPID != output[selected].id)
        {
            addGanttEntry(
                gantt,
                ganttCount,
                output[selected].id,
                currentTime,
                currentTime + 1);

            lastPID = output[selected].id;
        }
        else
        {
            gantt[*ganttCount - 1].end++;
        }

        output[selected].remainingTime--;

        currentTime++;

        if (output[selected].remainingTime == 0)
        {
            finishProcess(
                &output[selected],
                currentTime);

            completed++;
        }
    }

    calculateStatistics(
        output,
        n,
        stats);

    stats->totalBurstTime =
        totalBurst;

    stats->totalIdleTime =
        idleTime;

    stats->totalExecutionTime =
        currentTime;

    stats->cpuUtilization =
        ((double)totalBurst /
         currentTime) *
        100.0;

    stats->throughput =
        (double)n /
        currentTime;
}

/* ===========================================================
                    SRTF WRAPPER
===========================================================*/

void srtf(Process p[], int n)
{
    Process result[MAX_PROCESSES];

    Statistics stats;

    GanttEntry gantt[MAX_GANTT_ENTRIES];

    int ganttCount;

    runSrtfSimulation(
        p,
        n,
        result,
        &stats,
        gantt,
        &ganttCount);

    printf("\n=========================================\n");
    printf("SRTF Scheduling\n");
    printf("=========================================\n");

    printTable(result, n);

    printStatistics(&stats);

    printGanttChart(
        gantt,
        ganttCount);
}
/* ===========================================================
                    ROUND ROBIN
===========================================================

Algorithm:
    Round Robin

Time Complexity:
    O(n²)

Space Complexity:
    O(n)

Advantages:
    • Fair CPU sharing
    • Excellent response time
    • Suitable for Time Sharing Systems

Disadvantages:
    • Too small quantum → many context switches
    • Too large quantum → behaves like FCFS

===========================================================*/

void runRoundRobinSimulation(
    const Process input[],
    int n,
    int quantum,
    Process output[],
    Statistics *stats,
    GanttEntry gantt[],
    int *ganttCount)
{
    copyProcesses(output, input, n);

    resetProcesses(output, n);

    sortByArrival(output, n);

    *ganttCount = 0;

    int queue[MAX_PROCESSES * 20];

    int front = 0;
    int rear = 0;

    bool inQueue[MAX_PROCESSES] = {false};

    int currentTime = 0;

    int completed = 0;

    int totalBurst = 0;

    int idleTime = 0;

    int lastPID = -1;

    for (int i = 0; i < n; i++)
        totalBurst += output[i].burstTime;

    while (completed < n)
    {
        /* Add newly arrived processes */

        for (int i = 0; i < n; i++)
        {
            if (!output[i].finished &&
                !inQueue[i] &&
                output[i].arrivalTime <= currentTime)
            {
                queue[rear++] = i;
                inQueue[i] = true;
            }
        }

        /* CPU Idle */

        if (front == rear)
        {
            if (lastPID != 0)
            {
                addGanttEntry(
                    gantt,
                    ganttCount,
                    0,
                    currentTime,
                    currentTime + 1);

                lastPID = 0;
            }
            else
            {
                gantt[*ganttCount - 1].end++;
            }

            idleTime++;
            currentTime++;

            continue;
        }

        int idx = queue[front++];

        inQueue[idx] = false;

        if (output[idx].startTime == -1)
        {
            output[idx].startTime = currentTime;

            output[idx].responseTime =
                currentTime -
                output[idx].arrivalTime;
        }

        if (lastPID != output[idx].id)
        {
            addGanttEntry(
                gantt,
                ganttCount,
                output[idx].id,
                currentTime,
                currentTime);

            lastPID = output[idx].id;
        }

        int slice =
            output[idx].remainingTime < quantum ? output[idx].remainingTime : quantum;

        for (int t = 0; t < slice; t++)
        {
            currentTime++;

            gantt[*ganttCount - 1].end++;

            output[idx].remainingTime--;

            /* New arrivals during execution */

            for (int i = 0; i < n; i++)
            {
                if (!output[i].finished &&
                    !inQueue[i] &&
                    i != idx &&
                    output[i].arrivalTime == currentTime)
                {
                    queue[rear++] = i;
                    inQueue[i] = true;
                }
            }

            if (output[idx].remainingTime == 0)
                break;
        }

        if (output[idx].remainingTime == 0)
        {
            finishProcess(
                &output[idx],
                currentTime);

            completed++;
        }
        else
        {
            queue[rear++] = idx;
            inQueue[idx] = true;
        }
    }

    calculateStatistics(
        output,
        n,
        stats);

    stats->totalBurstTime = totalBurst;

    stats->totalIdleTime = idleTime;

    stats->totalExecutionTime = currentTime;

    stats->cpuUtilization =
        ((double)totalBurst / currentTime) * 100.0;

    stats->throughput =
        (double)n / currentTime;
}

/* ===========================================================
                    ROUND ROBIN WRAPPER
===========================================================*/

void roundRobin(
    Process p[],
    int n,
    int quantum)
{
    Process result[MAX_PROCESSES];

    Statistics stats;

    GanttEntry gantt[MAX_GANTT_ENTRIES];

    int ganttCount;

    runRoundRobinSimulation(
        p,
        n,
        quantum,
        result,
        &stats,
        gantt,
        &ganttCount);

    printf("\n=========================================\n");
    printf("Round Robin Scheduling\n");
    printf("=========================================\n");

    printTable(result, n);

    printStatistics(&stats);

    printGanttChart(
        gantt,
        ganttCount);
}
/* ===========================================================
                    COMPARE ALL ALGORITHMS
===========================================================*/

void compareAllAlgorithms(
    Process p[],
    int n,
    int quantum)
{
    Process result[MAX_PROCESSES];

    Statistics stats[4];

    GanttEntry gantt[MAX_GANTT_ENTRIES];

    int ganttCount;

    const char *names[] =
        {
            "FCFS",
            "SJF",
            "SRTF",
            "Round Robin"};

    runFcfsSimulation(
        p,
        n,
        result,
        &stats[0],
        gantt,
        &ganttCount);

    runSjfSimulation(
        p,
        n,
        result,
        &stats[1],
        gantt,
        &ganttCount);

    runSrtfSimulation(
        p,
        n,
        result,
        &stats[2],
        gantt,
        &ganttCount);

    runRoundRobinSimulation(
        p,
        n,
        quantum,
        result,
        &stats[3],
        gantt,
        &ganttCount);

    printf("\n=============================================================\n");
    printf("               COMPARISON OF ALL ALGORITHMS\n");
    printf("=============================================================\n\n");

    printf("%-15s %-12s %-12s %-12s %-12s %-12s\n",
           "Algorithm",
           "Avg WT",
           "Avg TAT",
           "Avg RT",
           "CPU %",
           "Throughput");

    printf("-------------------------------------------------------------");
    printf("----------------------\n");

    int best = 0;

    for (int i = 0; i < 4; i++)
    {
        printf("%-15s %-12.2f %-12.2f %-12.2f %-11.2f %-12.2f\n",
               names[i],
               stats[i].avgWaitingTime,
               stats[i].avgTurnaroundTime,
               stats[i].avgResponseTime,
               stats[i].cpuUtilization,
               stats[i].throughput);

        if (stats[i].avgWaitingTime <
            stats[best].avgWaitingTime)
        {
            best = i;
        }
    }

    printf("\n");

    printf("Best Algorithm (Lowest Average Waiting Time): %s\n",
           names[best]);

    printf("\n");

    printf("=============================================================\n");
    printf("Simulation Finished\n");
    printf("=============================================================\n");

    printf("Processes            : %d\n", n);
    printf("Best Algorithm       : %s\n", names[best]);
    printf("Average Waiting Time : %.2f\n",
           stats[best].avgWaitingTime);
    printf("Average Turnaround   : %.2f\n",
           stats[best].avgTurnaroundTime);
    printf("Average Response     : %.2f\n",
           stats[best].avgResponseTime);
    printf("CPU Utilization      : %.2f %%\n",
           stats[best].cpuUtilization);
    printf("Throughput           : %.2f process/unit\n",
           stats[best].throughput);

    printf("=============================================================\n");
}