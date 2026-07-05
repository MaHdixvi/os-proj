#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_PROCESSES 100
#define MAX_GANTT_ENTRIES 10000

/*=========================================================
    Process Structure
=========================================================*/
typedef struct
{
    int id;

    int arrivalTime;
    int burstTime;
    int remainingTime;

    int startTime;
    int completionTime;

    int turnaroundTime;
    int waitingTime;
    int responseTime;

    bool finished;

} Process;

/*=========================================================
    Statistics
=========================================================*/
typedef struct
{
    double avgWaitingTime;
    double avgTurnaroundTime;
    double avgResponseTime;

    double cpuUtilization;
    double throughput;

    int totalBurstTime;
    int totalIdleTime;
    int totalExecutionTime;

} Statistics;

/*=========================================================
    Gantt Chart Entry
=========================================================*/
typedef struct
{
    int pid;
    int start;
    int end;

} GanttEntry;

/*=========================================================
    Public Scheduling Algorithms
=========================================================*/

void fcfs(Process processes[], int n);

void sjf(Process processes[], int n);

void srtf(Process processes[], int n);

void roundRobin(Process processes[], int n, int quantum);

void compareAllAlgorithms(Process processes[], int n, int quantum);

/*=========================================================
    Simulation Functions
=========================================================*/

void runFcfsSimulation(
    const Process input[],
    int n,
    Process output[],
    Statistics *stats,
    GanttEntry gantt[],
    int *ganttCount);

void runSjfSimulation(
    const Process input[],
    int n,
    Process output[],
    Statistics *stats,
    GanttEntry gantt[],
    int *ganttCount);

void runSrtfSimulation(
    const Process input[],
    int n,
    Process output[],
    Statistics *stats,
    GanttEntry gantt[],
    int *ganttCount);

void runRoundRobinSimulation(
    const Process input[],
    int n,
    int quantum,
    Process output[],
    Statistics *stats,
    GanttEntry gantt[],
    int *ganttCount);

/*=========================================================
    Internal Helper Functions
=========================================================*/

void calculateStatistics(
    const Process processes[],
    int n,
    Statistics *stats);

void displayAlgorithmResult(
    const char *algorithmName,
    Process processes[],
    int n,
    Statistics *stats,
    GanttEntry gantt[],
    int ganttCount);

#endif