// C program for implementation of Simulation 
#include<stdio.h> 
#include<limits.h>
#include<stdlib.h>
#include "process.h"
#include "util.h"


// Function to find the waiting time for all  
// processes (Round Robin)
void findWaitingTimeRR(ProcessType plist[], int n,int quantum) 
{
    int rem_bt[n]; 
    int current_time = 0;
    
    // 1. Initialize rem_bt[] and waiting times
    for (int i = 0; i < n; i++) {
        rem_bt[i] = plist[i].bt;
        plist[i].wt = 0; 
    }
    
    // An array to hold the last time a process was run/finished (its turn around time)
    // This is needed to calculate waiting time correctly if arrival time is non-zero
    int last_run_time[n]; 
    for(int i = 0; i < n; i++) {
        last_run_time[i] = plist[i].art;
    }

    // Use a simple queue for RR order, although a simple loop works if all processes are considered
    int complete = 0;
    
    while(complete != n) {
        int process_executed_in_cycle = 0;

        for (int i = 0; i < n; i++) {
            // Check if the process has arrived AND is not done
            if (plist[i].art <= current_time && rem_bt[i] > 0) {
                process_executed_in_cycle = 1;
                
                int time_slice = (rem_bt[i] > quantum) ? quantum : rem_bt[i];

                // Update waiting time (the time spent waiting *since it last ran).
                // Wait time for this slice = Current Time - Last Time it Ran/Arrived
                plist[i].wt += (current_time - last_run_time[i]);
                
                // Advance current time
                current_time += time_slice;
                
                // Update remaining burst time
                rem_bt[i] -= time_slice;
                
                // Record the time this process finished its slice (i.e., the current time)
                last_run_time[i] = current_time;

                if (rem_bt[i] == 0) {
                    complete++;
                    // Final waiting time is correct because last_run_time[i] is now the finish time
                    // but we need to subtract the final burst time from the completion time (last_run_time[i])
                    // The waiting time is already accumulated correctly above.
                }
            }
        }
        
        if (process_executed_in_cycle == 0) {
            current_time++;
        }
    }
} 

// Function to find the waiting time for all  
// processes (Shortest Remaining Time First - Preemptive SJF)
void findWaitingTimeSJF(ProcessType plist[], int n)
{
    int rem_bt[n];
    for (int i = 0; i < n; i++) {
        rem_bt[i] = plist[i].bt;
    }

    int complete = 0;
    int t = 0; // Current time

    while (complete != n) {
        int shortest_job_index = -1;
        int min_rem_bt = INT_MAX;

        for (int j = 0; j < n; j++) {
            //Check if the process has arrived AND has remaining time
            if (plist[j].art <= t && rem_bt[j] > 0) {
                if (rem_bt[j] < min_rem_bt) {
                    min_rem_bt = rem_bt[j];
                    shortest_job_index = j;
                }
            }
        }
        
        // If no process has arrived yet, advance time and continue (CPU Idle)
        if (shortest_job_index == -1) {
            t++;
            continue;
        }

        // Process the shortest job for 1 unit of time
        rem_bt[shortest_job_index]--;
        t++;

        if (rem_bt[shortest_job_index] == 0) {
            complete++;
            int finish_time = t;
            
            // Calculate waiting time
            plist[shortest_job_index].wt = finish_time - plist[shortest_job_index].art - plist[shortest_job_index].bt;
            
            // Safety check for potential negative wait time if a process arrived late
            if (plist[shortest_job_index].wt < 0) {
                plist[shortest_job_index].wt = 0;
            }
        }
    }
} 

// Function to find the waiting time for all processes (Improved FCFS/Non-Preemptive)
void findWaitingTime(ProcessType plist[], int n)
{ 
    int current_time = 0;
    
    // Process 0
    // If first process arrives after time 0, the CPU is idle.
    if (plist[0].art > current_time) {
        current_time = plist[0].art; 
    }
    plist[0].wt = 0; // The first process to run waits 0 time after its arrival
    current_time += plist[0].bt; // Completion time of P0
 
    // calculating waiting time for subsequent processes
    for (int i = 1; i < n ; i++) 
    {
        int start_time = current_time;
        
        // If the current process arrives later than the previous process finished,
        // the CPU idles until its arrival. The start time is pushed to the arrival time.
        if (plist[i].art > current_time) {
            start_time = plist[i].art;
        }
        
        // Waiting Time = Start Time - Arrival Time
        plist[i].wt = start_time - plist[i].art;
        
        // Update current time (Completion Time of plist[i])
        current_time = start_time + plist[i].bt;
    }
} 
 
// Function to calculate turn around time
void findTurnAroundTime( ProcessType plist[], int n)
{ 
    // calculating turnaround time by adding bt[i] + wt[i] 
    for (int i = 0; i < n ; i++) 
        plist[i].tat = plist[i].bt + plist[i].wt; 
} 

// Function to sort the Process acc. to priority
int my_comparer(const void *this, const void *that)
{ 
    ProcessType *a = (ProcessType *)this;
    ProcessType *b = (ProcessType *)that;

    // Primary sort: Priority
    if (a->pri > b->pri)
        return -1; // a comes first
    else if (a->pri < b->pri)
        return 1; // b comes first
        
    // Secondary sort: Arrival Time
    else if (a->art < b->art)
        return -1;
    else if (a->art > b->art)
        return 1;
    else
        return 0;
} 

//Function to calculate average time
void findavgTimeFCFS( ProcessType plist[], int n) 
{ 
    qsort(plist, n, sizeof(ProcessType), my_comparer);
    
    findWaitingTime(plist, n); 
    findTurnAroundTime(plist, n); 
    
    printf("\n*********\nFCFS\n");
}

//Function to calculate average time
void findavgTimeSJF( ProcessType plist[], int n) 
{ 
    findWaitingTimeSJF(plist, n); 
    findTurnAroundTime(plist, n); 
    
    printf("\n*********\nSJF\n");
}

//Function to calculate average time
void findavgTimeRR( ProcessType plist[], int n, int quantum) 
{ 
    findWaitingTimeRR(plist, n, quantum); 
    findTurnAroundTime(plist, n); 
    
    printf("\n*********\nRR Quantum = %d\n", quantum);
}

//Function to calculate average time
void findavgTimePriority( ProcessType plist[], int n) 
{ 
    // 1- Sort the processes according to the priority (highest priority first).
    qsort(plist, n, sizeof(ProcessType), my_comparer);
    
    // 2- Apply the improved FCFS algorithm to the sorted list.
    findWaitingTime(plist, n); 
    findTurnAroundTime(plist, n);
 
    printf("\n*********\nPriority\n");
}

void printMetrics(ProcessType plist[], int n)
{
    int total_wt = 0, total_tat = 0; 
    float awt, att;
    
    printf("\tProcesses\tBurst time\tWaiting time\tTurn around time\n"); 
 
    for (int i=0; i<n; i++) 
    { 
        total_wt = total_wt + plist[i].wt; 
        total_tat = total_tat + plist[i].tat; 
        printf("\t%d\t\t%d\t\t%d\t\t%d\n", plist[i].pid, plist[i].bt, plist[i].wt, plist[i].tat); 
    } 
 
    awt = ((float)total_wt / (float)n);
    att = ((float)total_tat / (float)n);
    
    printf("\nAverage waiting time = %.2f", awt); 
    printf("\nAverage turn around time = %.2f\n", att); 
} 

ProcessType * initProc(char *filename, int *n) 
{
    FILE *input_file = fopen(filename, "r");
    if (!input_file) {
        fprintf(stderr, "Error: Invalid filepath\n");
        fflush(stdout);
        exit(0);
    }

    ProcessType *plist = parse_file(input_file, n);
 
    fclose(input_file);
 
    return plist;
}

// Driver code 
int main(int argc, char *argv[]) 
{ 
    int n; 
    int quantum = 2;

    ProcessType *proc_list;
 
    if (argc < 2) {
       fprintf(stderr, "Usage: ./schedsim <input-file-path>\n");
       fflush(stdout);
       return 1;
    }
    
 // FCFS
    n = 0;
    proc_list = initProc(argv[1], &n);
    findavgTimeFCFS(proc_list, n);
    printMetrics(proc_list, n);
    free(proc_list);
 
 // SJF
    n = 0;
    proc_list = initProc(argv[1], &n);
    findavgTimeSJF(proc_list, n); 
    printMetrics(proc_list, n);
    free(proc_list);
 
 // Priority
    n = 0; 
    proc_list = initProc(argv[1], &n);
    findavgTimePriority(proc_list, n); 
    printMetrics(proc_list, n);
    free(proc_list);
    
 // RR
    n = 0;
    proc_list = initProc(argv[1], &n);
    findavgTimeRR(proc_list, n, quantum); 
    printMetrics(proc_list, n);
    free(proc_list);
    
    return 0; 
}