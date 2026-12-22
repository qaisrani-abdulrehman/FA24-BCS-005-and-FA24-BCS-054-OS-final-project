#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <time.h>
#include <errno.h>

#define MAX 10

typedef struct {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    double actual_completion;
    int finished;
} Process;

Process p[MAX];
int n;
int *shared_remaining;

// Get current time in seconds
double get_time() {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);

    return t.tv_sec + t.tv_nsec / 1000000000.0;
}

// Wait for a child to stop or finish
int wait_child(int pid, int *status) {
    int result;

    do {
        result = waitpid(pid, status, WUNTRACED);
    } while (result == -1 && errno == EINTR);

    return result;
}

// Create real Linux child processes
void create_processes() {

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

    printf("\nCreating Linux child processes...\n");

    for (int i = 0; i < n; i++) {

        shared_remaining[i] = p[i].burst;

        p[i].remaining = p[i].burst;
        p[i].finished = 0;

        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            exit(1);
        }

        if (pid == 0) {

            // Child initially stops itself
            raise(SIGSTOP);

            while (shared_remaining[i] > 0) {

                // Simulate one unit of CPU execution
                sleep(1);

                shared_remaining[i]--;

                // Finish when burst time is completed
                if (shared_remaining[i] == 0) {
                    _exit(0);
                }

                // Stop until scheduler resumes this process
                raise(SIGSTOP);
            }

            _exit(0);
        }

        p[i].pid = pid;

        // Wait until child is stopped
        int status;

        if (wait_child(pid, &status) == -1) {
            perror("waitpid");
            exit(1);
        }

        printf("Process P%d created. PID = %d\n", i + 1, pid);
    }

    printf("\nAll child processes created successfully.\n");
}

// Execute one CPU time unit of a process
void execute_unit(int i, int *current_time, double start_time) {

    int status;
    pid_t pid = p[i].pid;

    // Resume child process
    kill(pid, SIGCONT);

    // Wait until child stops or finishes
    if (wait_child(pid, &status) == -1) {
        perror("waitpid");
        exit(1);
    }

    (*current_time)++;

    p[i].remaining = shared_remaining[i];

    // Check whether process has completed
    if (WIFEXITED(status)) {

        p[i].finished = 1;

        p[i].completion = *current_time;

        p[i].actual_completion = get_time() - start_time;
    }
}

// Select next process for FCFS or SJF
int select_process(int current_time, int algorithm) {

    int selected = -1;

    for (int i = 0; i < n; i++) {

        if (p[i].finished || p[i].arrival > current_time)
            continue;

        if (selected == -1) {
            selected = i;
        }

        else if (algorithm == 1) {

            // FCFS: earliest arrival time
            if (p[i].arrival < p[selected].arrival)
                selected = i;
        }

        else if (algorithm == 2) {

            // SJF: shortest burst time
            if (p[i].burst < p[selected].burst)
                selected = i;
        }
    }

    return selected;
}

// Find next available process for Round Robin
int select_rr(int current_time, int start) {

    for (int j = 0; j < n; j++) {

        int i = (start + j) % n;

        if (!p[i].finished &&
            p[i].arrival <= current_time) {

            return i;
        }
    }

    return -1;
}

// Run FCFS and SJF
void run_non_preemptive(int algorithm) {

    int current_time = 0;
    int completed = 0;

    double start_time = get_time();

    while (completed < n) {

        int i = select_process(current_time, algorithm);

        // CPU idle when no process has arrived
        if (i == -1) {

            sleep(1);
            current_time++;

            continue;
        }

        // Execute selected process until completion
        while (!p[i].finished) {

            execute_unit(i, &current_time, start_time);
        }

        completed++;
    }
}

// Run Round Robin
void run_round_robin(int quantum) {

    int current_time = 0;
    int completed = 0;
    int next = 0;

    double start_time = get_time();

    while (completed < n) {

        int i = select_rr(current_time, next);

        // CPU idle
        if (i == -1) {

            sleep(1);
            current_time++;

            continue;
        }

        int count = 0;

        // Execute process for its time quantum
        while (count < quantum && !p[i].finished) {

            execute_unit(i, &current_time, start_time);

            count++;

        }

        if (p[i].finished) {
            completed++;
        }

        // Next process in circular order
        next = (i + 1) % n;
    }
}

// Display scheduling results
void display_results() {

    double total_simulated = 0;
    double total_actual = 0;

    printf("\n");
    printf("============================================================\n");
    printf("                 SCHEDULING RESULTS\n");
    printf("============================================================\n");

    printf("%-8s %-6s %-6s %-6s %-8s %-12s\n",
           "Process", "AT", "BT", "CT", "Sim TAT", "Actual TAT");

    printf("------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {

        int simulated_tat =
            p[i].completion - p[i].arrival;

        double actual_tat =
            p[i].actual_completion - p[i].arrival;

        total_simulated += simulated_tat;
        total_actual += actual_tat;

        printf("P%-7d %-6d %-6d %-6d %-8d %-12.2f\n",
               i + 1,
               p[i].arrival,
               p[i].burst,
               p[i].completion,
               simulated_tat,
               actual_tat);
    }

    printf("------------------------------------------------------------\n");

    printf("Average Simulated TAT: %.2f\n",
           total_simulated / n);

    printf("Average Actual TAT: %.2f seconds\n",
           total_actual / n);

    printf("============================================================\n");
}

// Main function
int main() {

    int choice;
    int quantum;

    while (1) {

        printf("\n");
        printf("========================================\n");
        printf("       PROCESS SCHEDULER SIMULATOR\n");
        printf("========================================\n");

        printf("1. Enter Process Details\n");
        printf("2. FCFS Scheduling\n");
        printf("3. SJF Scheduling\n");
        printf("4. Round Robin Scheduling\n");
        printf("5. Exit\n");

        printf("========================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {

            printf("\nEnter number of processes (1-%d): ", MAX);
            scanf("%d", &n);

            if (n < 1 || n > MAX) {
                printf("Invalid number of processes.\n");
                n = 0;
                continue;
            }

            for (int i = 0; i < n; i++) {

                printf("\nProcess P%d\n", i + 1);

                printf("Arrival Time: ");
                scanf("%d", &p[i].arrival);

                printf("Burst Time: ");
                scanf("%d", &p[i].burst);

                if (p[i].arrival < 0 || p[i].burst <= 0) {
                    printf("Invalid process details.\n");
                    n = 0;
                    break;
                }
            }

        }

        else if (choice >= 2 && choice <= 4) {

            if (n <= 0) {
                printf("\nPlease enter process details first.\n");
                continue;
            }

            if (choice == 4) {

                printf("\nEnter Time Quantum: ");
                scanf("%d", &quantum);

                if (quantum <= 0) {
                    printf("Invalid time quantum.\n");
                    continue;
                }
            }

            printf("\nPreparing scheduler...\n");

            create_processes();

            if (choice == 2) {

                printf("\nExecuting FCFS Scheduling...\n");

                run_non_preemptive(1);
            }

            else if (choice == 3) {

                printf("\nExecuting SJF Scheduling...\n");

                run_non_preemptive(2);
            }

            else {

                printf("\nExecuting Round Robin Scheduling...\n");

                run_round_robin(quantum);
            }

            display_results();

            // Release shared memory
            for (int i = 0; i < n; i++) {

                waitpid(p[i].pid, NULL, 0);
            }

            munmap(shared_remaining, n * sizeof(int));

            n = 0;

        }

        else if (choice == 5) {

            printf("\nExiting Process Scheduler Simulator.\n");
            break;

        }

        else {

            printf("\nInvalid choice. Try again.\n");
        }
    }

    return 0;
}
