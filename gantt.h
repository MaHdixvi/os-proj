#ifndef GANTT_H
#define GANTT_H

#include "scheduler.h"

/*=========================================================
    Gantt Chart Functions
=========================================================*/

/*
 * Add a new Gantt entry.
 *
 * If the last entry belongs to the same process,
 * it is merged automatically.
 */
void addGanttEntry(
    GanttEntry gantt[],
    int *count,
    int pid,
    int start,
    int end);

/*
 * Print Gantt Chart.
 */
void printGanttChart(
    const GanttEntry gantt[],
    int count);

/*
 * Clear Gantt Chart.
 */
void resetGanttChart(
    GanttEntry gantt[],
    int *count);

#endif