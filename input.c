#include "input.h"
#include <string.h>

/*
------------------------------------------------------------
Read a validated integer from the user.
------------------------------------------------------------
*/
int inputInteger(const char *prompt, int minValue, int maxValue)
{
    char buffer[128];
    long value;
    char extra;

    while (1)
    {
        printf("%s", prompt);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            printf("Input error. Try again.\n");
            continue;
        }

        /* Reject inputs like: 12abc */
        if (sscanf(buffer, "%ld %c", &value, &extra) != 1)
        {
            printf("Invalid input. Please enter an integer.\n");
            continue;
        }

        if (value < minValue || value > maxValue)
        {
            printf("Value must be between %d and %d.\n",
                   minValue,
                   maxValue);
            continue;
        }

        return (int)value;
    }
}

/*
------------------------------------------------------------
Checks whether a Process ID already exists.
------------------------------------------------------------
*/
bool pidExists(const Process processes[],
               int count,
               int pid)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (processes[i].id == pid)
        {
            return true;
        }
    }

    return false;
}

/*
------------------------------------------------------------
Initialize runtime scheduling fields.
------------------------------------------------------------
*/
void initializeProcess(Process *p)
{
    p->remainingTime = p->burstTime;

    p->completionTime = 0;
    p->turnaroundTime = 0;
    p->waitingTime = 0;
    p->responseTime = -1;
    p->startTime = -1;

    p->finished = 0;
}

/*
------------------------------------------------------------
Read all process information.
------------------------------------------------------------
*/
void inputProcesses(Process processes[],
                    int n)
{
    int i;
    int pid;

    for (i = 0; i < n; i++)
    {
        printf("\n");
        printf("=====================================\n");
        printf("Process %d\n", i + 1);
        printf("=====================================\n");

        while (1)
        {
            pid = inputInteger(
                "Enter Process ID (0 = Auto): ",
                0,
                INT_MAX);

            /* Auto generate unique PID */
            if (pid == 0)
            {
                pid = i + 1;

                while (pidExists(processes, i, pid))
                {
                    pid++;
                }

                printf("Generated PID: %d\n", pid);
                break;
            }

            if (pidExists(processes, i, pid))
            {
                printf("\n");
                printf("ERROR: Process ID %d already exists.\n",
                       pid);
                printf("Please choose another ID.\n\n");
                continue;
            }

            break;
        }

        processes[i].id = pid;

        processes[i].arrivalTime =
            inputInteger(
                "Arrival Time : ",
                0,
                INT_MAX);

        processes[i].burstTime =
            inputInteger(
                "Burst Time   : ",
                1,
                INT_MAX);

        initializeProcess(&processes[i]);
    }
}