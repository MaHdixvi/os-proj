#ifndef UTILS_H
#define UTILS_H

#include "scheduler.h"

/*=========================================================
    Utility Functions
=========================================================*/

/*
 * Copy process array.
 *
 * Parameters:
 *      destination : destination array
 *      source      : source array
 *      n           : number of processes
 */
void copyProcesses(
    Process destination[],
    const Process source[],
    int n);

/*
 * Reset runtime fields before each simulation.
 */
void resetProcesses(
    Process processes[],
    int n);

/*
 * Sort processes by arrival time.
 *
 * Primary Key   : Arrival Time
 * Secondary Key : Process ID
 *
 * Stable sort.
 */
void sortByArrival(
    Process processes[],
    int n);

/*
 * Sort by Burst Time.
 *
 * Primary Key   : Burst Time
 * Secondary Key : Arrival Time
 * Third Key     : Process ID
 */
void sortByBurst(
    Process processes[],
    int n);

/*
 * Sort by Process ID.
 */
void sortById(
    Process processes[],
    int n);

/*
 * Returns index of earliest arrival.
 */
int earliestArrival(
    const Process processes[],
    int n);

/*
 * Returns largest completion time.
 */
int latestCompletion(
    const Process processes[],
    int n);

/*
 * Returns total burst time.
 */
int totalBurstTime(
    const Process processes[],
    int n);

/*
 * Print process table.
 */
void printTable(
    const Process processes[],
    int n);

/*
 * Swap two processes.
 */
void swapProcess(
    Process *a,
    Process *b);

#endif