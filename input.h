#ifndef INPUT_H
#define INPUT_H

#include "scheduler.h"

/* ===========================
   Input Functions
   =========================== */

/*
 * Reads a validated integer from the user.
 *
 * Parameters:
 *   prompt   : Message displayed to the user
 *   minValue : Minimum acceptable value
 *   maxValue : Maximum acceptable value
 *
 * Returns:
 *   A valid integer entered by the user.
 */
int inputInteger(
    const char *prompt,
    int minValue,
    int maxValue);

/*
 * Reads all process information.
 *
 * Parameters:
 *   processes : Process array
 *   n         : Number of processes
 *
 * Notes:
 *   - Automatically initializes runtime fields.
 *   - Prevents duplicate Process IDs.
 *   - Allows PID = 0 for auto generation.
 */
void inputProcesses(
    Process processes[],
    int n);

/*
 * Returns true if PID already exists.
 */
bool pidExists(
    const Process processes[],
    int count,
    int pid);

/*
 * Initializes runtime scheduling fields.
 */
void initializeProcess(
    Process *p);

#endif