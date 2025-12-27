/*
 * ===============================================================================
 * PRIORITY PREEMPTIVE WITH ROUND ROBIN TIE-BREAKING - COMPLETED IMPLEMENTATION
 * ===============================================================================
 * 
 * ALGORITHM OVERVIEW:
 * -------------------
 * This algorithm combines **priority-based preemptive scheduling** with
 * **Round Robin (RR)** tie-breaking. The process with the **highest priority**
 * (lowest number) runs. When multiple processes share the same highest priority,
 * they are scheduled in a Round Robin fashion using the given time quantum.
 * 
 * Preemption occurs whenever a new process with a **higher priority (lower number)**
 * arrives during execution.
 *
 * KEY CHARACTERISTICS:
 * --------------------
 * - Preemptive: A higher-priority process can interrupt the current one
 * - Priority-based: Lower numeric priority = higher scheduling priority
 * - Round Robin for ties: Applies only among processes with the same priority
 * 
 * ===============================================================================
 */

#include "CPU_scheduler.h"

/* ========================================================================================*/
/**
 * @brief Priority Preemptive with Round Robin Tie-Breaking
 * 
 * @param ctx Pointer to scheduler context (processes and their info)
 * @param time_quantum Time slice for Round Robin among same-priority processes
 */
void priority_preemptive_rr(SchedulerContext *ctx, int time_quantum)
{
    // Step 1: Input validation
    if (time_quantum <= 0) {
        fprintf(stderr, "Error: Time quantum must be positive\n");
        return;
    }

    // Step 2: Reset process states
    reset_process_states(ctx);

    // Step 3: Initialize variables
    int n = ctx->num_processes;
    int current_time = 0;
    int completed = 0;
    bool finished[MAX_PROCESSES] = {false};

    // Step 4: Main scheduling loop
    while (completed < n)
    {
        // Step 4a: Find the current highest priority among arrived processes
        int highest_priority = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!finished[i] && ctx->processes[i].arrival_time <= current_time) {
                if (ctx->processes[i].priority < highest_priority)
                    highest_priority = ctx->processes[i].priority;
            }
        }

        // Step 4b: Collect all processes with that highest priority
        int ready_processes[MAX_PROCESSES];
        int ready_count = 0;

        for (int i = 0; i < n; i++) {
            if (!finished[i] &&
                ctx->processes[i].arrival_time <= current_time &&
                ctx->processes[i].priority == highest_priority)
            {
                ready_processes[ready_count++] = i;
            }
        }

        // Step 4c: If no processes are ready, jump to next arrival
        if (ready_count == 0) {
            int next_arrival = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!finished[i] && ctx->processes[i].arrival_time > current_time) {
                    if (ctx->processes[i].arrival_time < next_arrival)
                        next_arrival = ctx->processes[i].arrival_time;
                }
            }
            if (next_arrival == INT_MAX)
                break;
            current_time = next_arrival;
            continue;
        }

        // Step 5: Apply Round Robin among ready processes (same priority)
        for (int i = 0; i < ready_count && completed < n; i++) {
            int idx = ready_processes[i];
            if (finished[idx]) continue;

            Process *p = &ctx->processes[idx];

            // Determine execution time: min(remaining_time, time_quantum)
            int time_to_execute = (p->remaining_time < time_quantum)
                                    ? p->remaining_time
                                    : time_quantum;

            bool preempted = false;

            // Execute one time unit at a time to check preemption
            for (int t = 0; t < time_to_execute; t++) {
                current_time++;
                p->remaining_time--;

                // Check for preemption by a higher-priority arrival
                for (int j = 0; j < n; j++) {
                    if (!finished[j] &&
                        ctx->processes[j].arrival_time == current_time &&
                        ctx->processes[j].priority < p->priority)
                    {
                        preempted = true;
                        break;
                    }
                }

                if (preempted)
                    break;
            }

            // If completed, record completion time
            if (p->remaining_time == 0) {
                p->completion_time = current_time;
                finished[idx] = true;
                completed++;
            }

            // If preempted, break RR cycle immediately to re-evaluate
            if (preempted)
                break;
        }
    }

    // Step 6: Display results
    display_results(ctx, "PRIORITY_PREEMPTIVE_WITH_RR");
}

/* ========================================================================================*/
/*
 * TESTING YOUR IMPLEMENTATION:
 * ----------------------------
 * 1. Compile: make
 * 2. Run: ./scheduler < Testing/Testcases/input1.txt
 * 3. Compare with Testing/Expected_output/output1.txt
 *
 * EXAMPLE SCENARIO:
 * -----------------
 * Time 0: P1(priority=3) starts
 * Time 1: P2(priority=1) arrives → preempts P1
 * Time 2: P3(priority=1) arrives → RR among P2 and P3
 * Time 5: P2 completes → P3 runs next
 * Time 8: Higher priority processes finish → P1 resumes
 *
 * ROUND ROBIN WITHIN SAME PRIORITY:
 * ---------------------------------
 * Priority = 1 processes: P2, P3, P4
 * Each runs for quantum=3, rotating until all complete.
 *
 * DEBUGGING TIPS:
 * ---------------
 * - Print which process executes at each time unit
 * - Track highest_priority at each iteration
 * - Ensure preemption triggers immediately when higher-priority arrives
 * - Confirm RR rotation happens only among equal-priority processes
 */

