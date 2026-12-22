# FA24-BCS-005-and-FA24-BCS-054-OS-final-project
OS-Process-Scheduler-Simulator
COMSATS UNIVERSITY ISLAMABAD
OPERATING SYSTEMS LAB
PROCESS SCHEDULER
Implementation of FCFS, SJF and Round Robin using Linux Processes

Submitted by	Abdul Rehman Qaisrani
Abdur rehman moin
Registration No.	FA24-BCS-005
FA24-bcs-054
Department	Computer Science
Course	Operating Systems Lab
Submission	Final Lab Project
Department of Computer Science

 Abstract
This project presents a Process Scheduler Simulator developed in the C programming language for a Linux-based operating system. It demonstrates three CPU scheduling algorithms: First Come First Served (FCFS), Shortest Job First (SJF), and Round Robin (RR). Unlike a purely mathematical simulation, the program creates real Linux child processes with fork(). Each child process represents a scheduled process and performs its CPU-time simulation in one-second units. The parent process acts as the scheduler and controls the children through SIGSTOP and SIGCONT signals. Shared memory created with mmap() allows the parent and child processes to access the remaining burst-time values. The program calculates completion time and turnaround time and displays a comparison of simulated and measured execution values. The project provides practical exposure to process creation, process synchronization, signals, shared memory, and CPU scheduling concepts.
1. Introduction
CPU scheduling is an essential function of an operating system. When multiple processes are ready to use the CPU, the scheduler selects which process should execute next. A scheduling policy affects waiting time, turnaround time, response time, and overall system behaviour. This project implements three commonly taught scheduling algorithms and connects their scheduling decisions with actual Linux child processes.
The program accepts the number of processes, arrival time, and burst time from the user. It then allows the user to select FCFS, SJF, or Round Robin. The parent process coordinates execution while each child represents an individual process. One simulated CPU time unit is represented by one second of child execution.
2. Project Objectives
•	Understand and implement basic CPU scheduling algorithms.
•	Create child processes using the fork() system call.
•	Control process execution using SIGSTOP and SIGCONT.
•	Use waitpid() to wait for child-process state changes.
•	Share process execution data using mmap() shared memory.
•	Calculate completion time and turnaround time.
•	Observe the difference between a logical scheduling simulation and measured wall-clock execution.
3. Related Work and Background
Operating systems use scheduling policies to allocate CPU time among competing processes. FCFS is a simple non-preemptive policy that serves processes in arrival order. SJF is a non-preemptive policy that chooses the available process with the smallest CPU burst. Round Robin is a preemptive policy in which each ready process receives a limited time slice, called the time quantum, before the scheduler moves to the next process.
In a conventional classroom simulator, these algorithms are often represented only through arrays and arithmetic. This project extends that approach by creating operating-system processes and using Linux process-control mechanisms to approximate the execution of each scheduled process. It is an educational simulator, not a replacement for the Linux kernel scheduler: the parent program makes the scheduling decisions, while the Linux kernel still handles the actual execution of the parent and child processes.
4. Scheduling Algorithms
4.1 First Come First Served (FCFS)
FCFS selects the process with the earliest arrival time among the processes that have arrived and have not completed. Once selected, the process runs until its burst time is fully consumed. It is non-preemptive, easy to implement, but a long process can delay shorter processes that are waiting behind it.
4.2 Shortest Job First (SJF)
The implemented SJF algorithm is non-preemptive. Whenever the CPU becomes available, the scheduler selects the arrived and unfinished process with the smallest original burst time. The selected process then runs to completion. SJF can reduce average waiting time in many workloads, but it requires knowledge or an estimate of burst time.
4.3 Round Robin (RR)
Round Robin gives each ready process a fixed time quantum. If a process does not finish within that quantum, it is stopped and the scheduler moves to the next available process in circular order. A smaller quantum improves responsiveness but increases switching overhead; a larger quantum makes Round Robin behave more like FCFS.
5. Tools and System Requirements
Component	Requirement / Use
Programming language	C
Operating environment	Linux or a Linux-compatible environment such as WSL
Compiler	GCC (GNU Compiler Collection)
Process creation	fork()
Process control	SIGSTOP and SIGCONT signals
Synchronization	waitpid()
Shared memory	mmap() with MAP_SHARED | MAP_ANONYMOUS
Timing	clock_gettime(CLOCK_MONOTONIC) and sleep()
6. System Design and Working
The program follows a parent–child process model. The main program is the parent scheduler. During process creation, it allocates a shared integer array and creates one child for every user-defined process. Each child initially stops itself with SIGSTOP. The parent waits for that stopped state before creating or registering the next child.
When the scheduling algorithm selects a process, the parent sends SIGCONT to its child. The child sleeps for one second to represent one CPU time unit, decreases its remaining burst time in shared memory, and then either exits if its burst is complete or stops itself again. The parent uses waitpid() with WUNTRACED to detect whether the child has stopped or exited. It then updates the simulated clock and the process information.
For FCFS and SJF, the selected process continues until completion. For Round Robin, the parent executes the selected process for at most the configured quantum and then advances to the next process in circular order. If no process has arrived, the scheduler simulates an idle CPU by sleeping for one second and incrementing the simulated clock.
7. Important Data Structures and System Calls
Element	Purpose
Process structure	Stores the child PID, arrival time, burst time, remaining time, completion time, measured completion value, and finished status.
fork()	Creates a child process. The child and parent follow different execution paths based on the returned PID.
mmap()	Allocates shared memory so that changes to remaining burst time made by a child are visible to the parent.
raise(SIGSTOP)	Stops the child process until the parent resumes it.
kill(pid, SIGCONT)	Sends SIGCONT to resume the selected child process.
waitpid(..., WUNTRACED)	Allows the parent to wait until a child stops or terminates.
WIFEXITED(status)	Checks whether the child terminated normally.
clock_gettime()	Reads a monotonic clock to measure elapsed real time.
munmap()	Releases the shared-memory mapping after scheduling is complete.
8. Functions Defined in the Project
get_time() — Returns the current monotonic time in seconds. It is used to measure elapsed real execution time.
wait_child() — Calls waitpid() and retries if the call is interrupted by a signal (errno == EINTR). The WUNTRACED option also reports stopped children.
create_processes() — Creates the shared-memory array, initializes process values, forks child processes, and waits for each child to stop initially.
execute_unit() — Resumes one child, waits for it to stop or exit, advances the simulated clock, and updates its remaining time and completion information.
select_process() — Selects an arrived unfinished process for FCFS or SJF based on the chosen algorithm.
select_rr() — Searches in circular order from a given index and returns the next arrived unfinished process for Round Robin.
run_non_preemptive() — Runs FCFS or SJF. The chosen process is allowed to finish before another process is selected.
run_round_robin() — Runs the Round Robin algorithm by giving each ready process up to the selected time quantum.
display_results() — Calculates and prints each process turnaround time and the average values.
main() — Displays the menu, accepts input, creates processes, invokes the selected scheduling algorithm, displays results, and releases resources.
9. Performance Measures and Calculations
The program uses the following scheduling terms:
•	Arrival Time (AT): the time at which a process becomes available for scheduling.
•	Burst Time (BT): the total CPU time required by a process.
•	Completion Time (CT): the simulated time at which a process finishes.
•	Turnaround Time (TAT): the total time from arrival until completion.
The simulated turnaround time is calculated as:
TAT = Completion Time − Arrival Time
The program also records elapsed wall-clock time at completion. This value is labelled “Actual TAT” in the output. However, the current implementation subtracts the integer arrival time directly from an elapsed wall-clock measurement. Since these values are not guaranteed to use the same time basis, the displayed Actual TAT is only an approximate experimental value and should not be treated as a formally valid turnaround-time measurement. A more rigorous implementation would record a real monotonic timestamp for each process arrival and subtract that timestamp from its real completion timestamp.
10. How to Compile and Run
Save the source code in a file named main.c. Compile it in a Linux terminal using GCC:
gcc main.c -o scheduler
Run the executable:
./scheduler
Choose option 1 and enter the process count, arrival times, and burst times. Then select FCFS, SJF, or Round Robin. For Round Robin, enter a positive time quantum when prompted. The program prints the process table and average turnaround-time values after execution.
11. Source Code Repository
The complete, executable source code is maintained in the project's public GitHub repository. The report includes selected implementation excerpts for explanation; the full source file can be viewed or downloaded from the repository.
GitHub repository: https://github.com/qaisrani-abdulrehman/FA24-BCS-005-and-FA24-BCS-054-OS-final-project
Repository file: main.c | Branch: main | Visibility: Public
11. Testing Plan
The following test cases can be used to verify the program. They are test inputs, not claimed execution results; actual output depends on the Linux environment and the values entered.
Test	Input scenario	Algorithm	Expected behaviour
1	Processes have different arrival times	FCFS	Available processes are selected in arrival order.
2	One short and one long available process	SJF	The process with the smaller burst is selected first.
3	Several processes with a quantum of 2	RR	Each ready process receives up to two time units per turn.
4	First process arrives after time zero	All	The scheduler remains idle until a process arrives.
5	Invalid process count or non-positive burst	Input	The program reports invalid input and returns to the menu.
12. Limitations and Possible Improvements
•	The simulator supports a maximum of ten processes.
•	Each simulated CPU unit uses sleep(1), so experiments take real time and are not suitable for fast large-scale testing.
•	The SJF implementation is non-preemptive; it does not implement Shortest Remaining Time First.
•	The actual turnaround-time calculation mixes wall-clock elapsed seconds with simulated arrival-time units. Real arrival timestamps should be stored to make this measure valid.
•	Input operations use scanf() without checking every return value, so robust input validation can be improved.
•	The program should handle partial fork() or mmap() failures by terminating already-created children and releasing allocated resources.
•	The final waitpid() loop may attempt to wait again for children already reaped by wait_child(); its return value is currently ignored. A separate child-reaped flag or removal of the redundant wait is preferable.
•	A future version could add Gantt-chart output, waiting time, response time, priority scheduling, and preemptive SJF.
13. Conclusion
The Process Scheduler Simulator demonstrates the working principles of FCFS, non-preemptive SJF, and Round Robin scheduling through a Linux parent–child process design. The project combines scheduling logic with practical operating-system concepts, including process creation, signals, synchronization, shared memory, and timing. It helps illustrate how a scheduler can control the execution order of multiple processes and calculate basic scheduling metrics. The project also highlights the importance of using consistent time units when measuring system performance. With improvements to timing, error handling, and reporting, the simulator can be extended into a more complete CPU scheduling demonstration tool.
14. References
1.	Silberschatz, A., Galvin, P. B., and Gagne, G., Operating System Concepts, sections on processes and CPU scheduling.
2.	Linux manual pages: fork(2), waitpid(2), mmap(2), kill(2), signal(7), clock_gettime(2), and sleep(3).
3.	GNU Compiler Collection (GCC) documentation.

 Appendix A — Complete Source Code
The following excerpts demonstrate the principal operating-system mechanisms and scheduling logic implemented in the project. They are selected portions of the submitted source file, not the complete program. The complete source code is available in the public GitHub repository linked in Section 11.
A. Process representation
typedef struct {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    double actual_completion;
    int finished;
} Process;
The structure stores the process ID, scheduling information, remaining burst time, completion data, and process status.
B. Shared memory allocation
shared_remaining = mmap(
    NULL,
    n * sizeof(int),
    PROT_READ | PROT_WRITE,
    MAP_SHARED | MAP_ANONYMOUS,
    -1,
    0
);
 
if (shared_remaining == MAP_FAILED) {
    perror("mmap");
    exit(1);
}
mmap() creates a shared memory region so that the parent scheduler can read remaining-time updates made by child processes.
C. Creating child processes
pid_t pid = fork();
 
if (pid < 0) {
    perror("fork");
    exit(1);
}
 
if (pid == 0) {
    raise(SIGSTOP);
 
    while (shared_remaining[i] > 0) {
        sleep(1);
        shared_remaining[i]--;
 
        if (shared_remaining[i] == 0)
            _exit(0);
 
        raise(SIGSTOP);
    }
}
fork() creates a real Linux child process. The child initially stops, simulates one CPU unit per second, updates shared memory, and stops again unless its burst is complete.
D. Parent controls child execution
kill(pid, SIGCONT);
 
if (wait_child(pid, &status) == -1) {
    perror("waitpid");
    exit(1);
}
 
(*current_time)++;
p[i].remaining = shared_remaining[i];
 
if (WIFEXITED(status)) {
    p[i].finished = 1;
    p[i].completion = *current_time;
}
SIGCONT resumes the selected child. waitpid() with WUNTRACED waits for it to stop or finish, allowing the parent to update scheduling state.
E. FCFS and SJF process selection
if (algorithm == 1) {
    if (p[i].arrival < p[selected].arrival)
        selected = i;
}
else if (algorithm == 2) {
    if (p[i].burst < p[selected].burst)
        selected = i;
}
For FCFS, the earliest-arrived available process is preferred. For non-preemptive SJF, the available process with the shortest burst is preferred.
F. Round Robin time quantum
while (count < quantum && !p[i].finished) {
    execute_unit(i, &current_time, start_time);
    count++;
}
 
if (p[i].finished)
    completed++;
 
next = (i + 1) % n;
Round Robin gives a process up to the selected quantum, then advances to the next process using circular indexing.
G. Turnaround-time calculation
int simulated_tat =
    p[i].completion - p[i].arrival;
 
total_simulated += simulated_tat;
 
printf("Average Simulated TAT: %.2f\n",
       total_simulated / n);
The simulator calculates turnaround time as completion time minus arrival time and then calculates the average across all processes.
Appendix B — Accessing the Complete Program
The complete C implementation, including all functions and menu-driven program logic, is available here: Open the public GitHub repository
To download the source, open main.c in the repository and use the Raw or Download option provided by GitHub.
