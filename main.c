#include "scheduler.h"
#include "utils.h"

int main(void)
{
    Process processes[MAX_PROCESSES];

    int choice;
    int n;
    int quantum;

    while (1)
    {
        printf("\n");
        printf("=========================================\n");
        printf("        CPU PROCESS SCHEDULER\n");
        printf("=========================================\n");
        printf("1. FCFS\n");
        printf("2. SJF\n");
        printf("3. SRTF\n");
        printf("4. Round Robin\n");
        printf("5. Compare All Algorithms\n");
        printf("6. Exit\n\n");

        choice = inputInteger(
            "Enter your choice: ",
            1,
            6);

        if (choice == 6)
        {
            printf("\nExiting scheduler...\n");
            break;
        }

        n = inputInteger(
            "\nEnter number of processes: ",
            1,
            MAX_PROCESSES);

        inputProcesses(processes, n);

        switch (choice)
        {
        case 1:

            fcfs(processes, n);

            break;

        case 2:

            sjf(processes, n);

            break;

        case 3:

            srtf(processes, n);

            break;

        case 4:

            quantum = inputInteger(
                "Enter Time Quantum: ",
                1,
                INT_MAX);

            roundRobin(
                processes,
                n,
                quantum);

            break;

        case 5:

            quantum = inputInteger(
                "Enter Time Quantum for Round Robin: ",
                1,
                INT_MAX);

            compareAllAlgorithms(
                processes,
                n,
                quantum);

            break;
        }

        printf("\n");
        printf("=========================================\n");
        printf("Simulation Finished\n");
        printf("=========================================\n");
    }

    return 0;
}