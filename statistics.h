#ifndef STATISTICS_H
#define STATISTICS_H

#include "scheduler.h"

/*=========================================================
    Statistics Functions
=========================================================*/

/*
 * Calculates all scheduling statistics.
 *
 * Parameters:
 *      processes : Process array
 *      n         : Number of processes
 *      stats     : Output statistics structure
 */
void calculateStatistics(
    const Process processes[],
    int n,
    Statistics *stats);

/*
 * Prints scheduling statistics.
 */
void printStatistics(
    const Statistics *stats);

/*
 * Prints the final simulation report.
 */
void printFinalReport(
    const char *algorithmName,
    int processCount,
    const Statistics *stats);

#endif