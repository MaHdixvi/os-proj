#include "utils.h"

/*=========================================================
    Swap Two Processes
=========================================================*/
void swapProcess(Process *a, Process *b)
{
    Process temp = *a;
    *a = *b;
    *b = temp;
}

/*=========================================================
    Copy Process Array
=========================================================*/
void copyProcesses(Process destination[],
                   const Process source[],
                   int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        destination[i] = source[i];
    }
}

/*=========================================================
    Reset Runtime Fields
=========================================================*/
void resetProcesses(Process processes[],
                    int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        processes[i].remainingTime = processes[i].burstTime;

        processes[i].completionTime = 0;
        processes[i].turnaroundTime = 0;
        processes[i].waitingTime = 0;

        processes[i].responseTime = -1;
        processes[i].startTime = -1;

        processes[i].finished = 0;
    }
}

/*=========================================================
    Stable Sort By Arrival Time
=========================================================*/
void sortByArrival(Process processes[],
                   int n)
{
    int i;
    int j;

    for (i = 1; i < n; i++)
    {
        Process key = processes[i];

        j = i - 1;

        while (j >= 0)
        {
            bool move = false;

            if (processes[j].arrivalTime > key.arrivalTime)
            {
                move = true;
            }
            else if (processes[j].arrivalTime == key.arrivalTime &&
                     processes[j].id > key.id)
            {
                move = true;
            }

            if (!move)
                break;

            processes[j + 1] = processes[j];
            j--;
        }

        processes[j + 1] = key;
    }
}

/*=========================================================
    Stable Sort By Burst Time
=========================================================*/
void sortByBurst(Process processes[],
                 int n)
{
    int i;
    int j;

    for (i = 1; i < n; i++)
    {
        Process key = processes[i];

        j = i - 1;

        while (j >= 0)
        {
            bool move = false;

            if (processes[j].burstTime > key.burstTime)
            {
                move = true;
            }
            else if (processes[j].burstTime == key.burstTime &&
                     processes[j].arrivalTime > key.arrivalTime)
            {
                move = true;
            }
            else if (processes[j].burstTime == key.burstTime &&
                     processes[j].arrivalTime == key.arrivalTime &&
                     processes[j].id > key.id)
            {
                move = true;
            }

            if (!move)
                break;

            processes[j + 1] = processes[j];
            j--;
        }

        processes[j + 1] = key;
    }
}

/*=========================================================
    Sort By Process ID
=========================================================*/
void sortById(Process processes[],
              int n)
{
    int i;
    int j;

    for (i = 1; i < n; i++)
    {
        Process key = processes[i];

        j = i - 1;

        while (j >= 0 && processes[j].id > key.id)
        {
            processes[j + 1] = processes[j];
            j--;
        }

        processes[j + 1] = key;
    }
}

/*=========================================================
    Earliest Arrival
=========================================================*/
int earliestArrival(const Process processes[],
                    int n)
{
    int earliest = INT_MAX;
    int i;

    for (i = 0; i < n; i++)
    {
        if (processes[i].arrivalTime < earliest)
        {
            earliest = processes[i].arrivalTime;
        }
    }

    return earliest;
}

/*=========================================================
    Latest Completion
=========================================================*/
int latestCompletion(const Process processes[],
                     int n)
{
    int latest = 0;
    int i;

    for (i = 0; i < n; i++)
    {
        if (processes[i].completionTime > latest)
        {
            latest = processes[i].completionTime;
        }
    }

    return latest;
}

/*=========================================================
    Total Burst Time
=========================================================*/
int totalBurstTime(const Process processes[],
                   int n)
{
    int sum = 0;
    int i;

    for (i = 0; i < n; i++)
    {
        sum += processes[i].burstTime;
    }

    return sum;
}

/*=========================================================
    Print Result Table
=========================================================*/
void printTable(const Process processes[],
                int n)
{
    int i;

    printf("\n");

    printf("--------------------------------------------------------------------------\n");
    printf("%-6s%-8s%-8s%-8s%-8s%-8s%-8s%-8s\n",
           "PID",
           "AT",
           "BT",
           "ST",
           "CT",
           "TAT",
           "WT",
           "RT");

    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < n; i++)
    {
        printf("P%-5d",
               processes[i].id);

        printf("%-8d",
               processes[i].arrivalTime);

        printf("%-8d",
               processes[i].burstTime);

        printf("%-8d",
               processes[i].startTime);

        printf("%-8d",
               processes[i].completionTime);

        printf("%-8d",
               processes[i].turnaroundTime);

        printf("%-8d",
               processes[i].waitingTime);

        printf("%-8d",
               processes[i].responseTime);

        printf("\n");
    }

    printf("--------------------------------------------------------------------------\n");
}