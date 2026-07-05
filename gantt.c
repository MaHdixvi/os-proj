#include "gantt.h"
#include <stdio.h>

/*=========================================================
    Reset Gantt Chart
=========================================================*/
void resetGanttChart(GanttEntry gantt[],
                     int *count)
{
    int i;

    for (i = 0; i < MAX_GANTT_ENTRIES; i++)
    {
        gantt[i].pid = -1;
        gantt[i].start = 0;
        gantt[i].end = 0;
    }

    *count = 0;
}

/*=========================================================
    Add New Gantt Entry

    If two consecutive entries belong to the same
    process, merge them automatically.
=========================================================*/
void addGanttEntry(GanttEntry gantt[],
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

    if (*count >= MAX_GANTT_ENTRIES)
        return;

    gantt[*count].pid = pid;
    gantt[*count].start = start;
    gantt[*count].end = end;

    (*count)++;
}

/*=========================================================
    Print Gantt Chart
=========================================================*/
void printGanttChart(const GanttEntry gantt[],
                     int count)
{
    int i;

    if (count == 0)
    {
        printf("\nNo Gantt Chart Available.\n");
        return;
    }

    printf("\n");
    printf("=========================================================\n");
    printf("                     GANTT CHART\n");
    printf("=========================================================\n\n");

    /* ---------- Upper Border ---------- */

    for (i = 0; i < count; i++)
    {
        printf("+---------");
    }

    printf("+\n");

    /* ---------- Process Names ---------- */

    for (i = 0; i < count; i++)
    {
        if (gantt[i].pid == 0)
        {
            printf("|  Idle   ");
        }
        else
        {
            printf("|   P%-3d ", gantt[i].pid);
        }
    }

    printf("|\n");

    /* ---------- Lower Border ---------- */

    for (i = 0; i < count; i++)
    {
        printf("+---------");
    }

    printf("+\n");

    /* ---------- Timeline ---------- */

    printf("%d", gantt[0].start);

    for (i = 0; i < count; i++)
    {
        printf("%9d", gantt[i].end);
    }

    printf("\n");

    /* ---------- Context Switch Count ---------- */

    printf("\nContext Switches : %d\n",
           (count > 0) ? count - 1 : 0);

    /* ---------- CPU Timeline ---------- */

    printf("Execution Order : ");

    for (i = 0; i < count; i++)
    {
        if (gantt[i].pid == 0)
            printf("Idle");
        else
            printf("P%d", gantt[i].pid);

        if (i != count - 1)
            printf(" -> ");
    }

    printf("\n");

    printf("=========================================================\n");
}