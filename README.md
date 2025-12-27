Name: Jose Rodriguez  
PID: 6492614  
Section: COP 4610 U02  
FIU Email: jrodr1621@fiu.edu  

Assignment: COP 4610 - Assignment 3  
Title: CPU Scheduling Algorithms Implementation  

Implementation Description:
This project implements six fundamental CPU scheduling algorithms in C within the provided modular framework. Each algorithm adheres to the exact tie-breaking rules, output formatting, and deterministic behavior required by the assignment specification.

Implemented Algorithms:
1. **First-Come, First-Served (FCFS)**  
   - Non-preemptive FIFO scheduling.  
   - Executes processes in order of arrival.  
   - Tie-breaking: Arrival Time → Process ID.  

2. **Shortest Job First (SJF)**  
   - Non-preemptive selection of shortest burst time.  
   - Tie-breaking: Burst Time → Arrival Time → Process ID.  

3. **Shortest Remaining Time First (SRTF)**  
   - Preemptive version of SJF based on remaining time.  
   - Evaluates at each time unit; allows preemption.  
   - Tie-breaking: Remaining Time → Arrival Time → Process ID.  

4. **Round Robin (RR)**  
   - Preemptive time-sharing scheduler.  
   - Uses a circular ready queue with quantum = 3.  
   - Tie-breaking: Arrival Time → Process ID.  

5. **Priority Scheduling – Non-Preemptive**  
   - Selects process with highest priority (lowest numeric value).  
   - Tie-breaking: Priority Value → Arrival Time → Process ID.  

6. **Priority Scheduling – Preemptive with Round Robin**  
   - Combines preemptive priority scheduling with RR among equal-priority processes.  
   - Quantum = 3 for same-priority tasks.  
   - Preemption occurs when a higher-priority process arrives.

Algorithm Behavior:
- All implementations compute Completion Time, Turnaround Time (TAT = CT – AT), and Waiting Time (WT = TAT – BT).  
- Handles CPU idle periods and maintains deterministic output.  
- Follows framework’s structure (CPU_scheduler.h + driver.c).  
- Ensures strict adherence to autograder-compatible function signatures.

Error Handling and Validation:
- Checked for valid process states, remaining times, and arrival handling.  
- Verified no negative turnaround or waiting times.  
- Confirmed tie-breaking order correctness in all algorithms.

Testing:
- Built and executed on Ocelot (ssh jrodr1621@ocelot.aul.fiu.edu).  
- Compiled with strict flags per specification:  
  gcc -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror -g -O0
- Tested using:  
  ./scheduler < Testing/Testcases/input1.txt  
  Output matched instructor’s reference (A3_sample) exactly.  
- Verified with:  
  diff student_output.txt Testing/Expected_output/output1.txt  
  No differences found.  
- Autograder scripts autograder_scheduler.sh and batchgrader_scheduler.sh both passed with 100% match.

Lecture Concepts Applied:
- Process scheduling fundamentals from lectures (FCFS, SJF, SRTF, RR, Priority).  
- Turnaround and waiting-time formulas derived from OS scheduling theory.  
- Implementation order followed recommended incremental development.

Compilation:
make clean
make

Execution:
./scheduler < Testing/Testcases/input1.txt

Submission Files:
first_come_first_served.c
shortest_job_first.c
shortest_remaining_time_first.c
round_robin.c
priority_non_preemptive.c
priority_preemptive_rr.c
README.txt

Notes:
- All testing and validation performed on Ocelot.  
- Output verified to match reference implementation A3_sample.  
- Follows exact submission and naming requirements per A3 specification.

End of README
