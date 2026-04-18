/*********************************************************************
 * Title: Homework 3
 * Author: Dillan Smith
 * Created: Oct 14, 2024
 *
 * This code mimics a round robin scheduler:
 * The main() function gets user input for the...
 *  - number of processes
 *  - burst times
 *  - arrival times
 *  - time slice
 * With the given inputs it initializes the processes using the
 * initialize_processes() function and stores them in an array.
 * Then, it 'runs' the processes with the round_robin_scheduler()
 * function and prints each processes completed time to the console.
 *
 * To compile: make
 * To run: ./rr_scheduler
 *********************************************************************/
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 100

typedef struct {
  int id;
  int arrival_time;
  int burst_time;
  int remaining_time;
  int completed;
} Process;

typedef struct {
  int *arr;   // the queue array
  int length; // track max length of queue
  int size;   // track current size of queue
  int cur;    // track current position in queue
} Queue;

void initialize_processes(Process processes[], int n, int burst_times[],
                          int arrival_times[]) {
  // Loop through each process and initalize fields;
  for (int i = 0; i < n; i++) {
    processes[i].id = i + 1;
    processes[i].arrival_time = arrival_times[i];
    processes[i].burst_time = processes[i].remaining_time = burst_times[i];
    processes[i].completed = -1; // init to -1, store completed after running
  }
}

// checks for the arrival of new processes
void check_arrival(Process processes[], int n, int time, Queue *q,
                   int *arrived_cnt, int (*arrived)[]) {

  bool arrival; // used to see if need to wait for processes to arrive
                // check for new process arrivals until one arrives

  for (int i = 0; i < n; i++) {
    arrival = false;
    // check if process has already been run/added to queue
    if (*arrived_cnt > 0) {
      for (int j = 0; j < *arrived_cnt; j++) {
        if ((*arrived)[j] == processes[i].id)
          arrival = true;
      }
    }
    // if process has not arrived before but has arrival < time
    if (!arrival && processes[i].arrival_time <= time) {
      arrival = true;
      // add process id to arrived ids
      (*arrived)[*arrived_cnt] = processes[i].id;
      (*arrived_cnt)++;
      // add process id to queue
      if ((*q).size == (*q).length) {
        // increase size of q arr if full
        (*q).arr = (int *)realloc((*q).arr, ((*q).length + n) * sizeof(int));
        (*q).length += n;
      }
      // add process to queue
      (*q).arr[(*q).size] = processes[i].id;
      // if first to arrive, set cur position to 0, else stays the same
      (*q).size == 0 ? (*q).cur = 0 : (*q).cur;
      // increment current size of queue
      (*q).size++;
    }
  }
}

// runs the process at the front of queue and returns the id
int run_process(Process *processes[], int *time, int time_slice, int *complete,
                Queue *q) {
  // run the first processes in queue and return it
  // if remaining_time <= time_slice run for remaining_time & complete
  // else run for time_slice
  // TODO: Run from queue
  int current_id = (*q).arr[(*q).cur];
  if ((*processes)[current_id - 1].remaining_time <= time_slice) {
    *time += (*processes)[current_id - 1].remaining_time;
    (*processes)[current_id - 1].remaining_time = 0;
    (*processes)[current_id - 1].completed = *time;
    (*complete)++;

    // TEST
    // printf("P%d, time=%d\n", (*processes)[current_id - 1].id, *time);

    // increment queue position
    (*q).cur++;

    return current_id;
  } else {
    *time += time_slice;
    (*processes)[current_id - 1].remaining_time -= time_slice;

    // TEST
    // printf("P%d, time=%d\n", (*processes)[current_id - 1].id, *time);

    // increment queue position
    (*q).cur++;

    return current_id;
  }

  return -1;
}

// adds passed id to end of queue array
void push(Process processes[], int ran_id, int n, Queue *q) {
  // make sure process is not completed
  if (processes[ran_id - 1].completed == -1) {
    // add process id to queue
    if ((*q).size == (*q).length) {
      // increase size of q arr if full
      (*q).arr = (int *)realloc((*q).arr, ((*q).length + n) * sizeof(int));
      (*q).length += n;
    }
    // add process to queue
    (*q).arr[(*q).size] = ran_id;
    // if first to arrive, set cur position to 0, else stays the same
    (*q).size == 0 ? (*q).cur = 0 : (*q).cur;
    // increment current size of queue
    (*q).size++;
  }
}

void round_robin_scheduler(Process processes[], int n, int time_slice) {
  // Loop through processes and simulate round robin execution
  int time = 0;        // tracks the current run time
  int complete = 0;    // tracks how many processes have completed
  int arrived_cnt = 0; // tracks how many processes arrived
  int arrived[n];      // stores id of arrived processes
  int ran_id;          // holds id of process the ran last

  // create/initialize a Queue to hold processes ready to run
  Queue q;
  q.arr = (int *)malloc(n * sizeof(int)); // allocate memory for queue
  q.length = n;
  q.size = 0;
  q.cur = -1;

  /*
    // Create & Test helper functions...
    // ------------------------------------------------------------------------
    // TODO: create a check_arrival function for new process

    // TEST: show arrived_cnt and queue size before check_arrival()
    printf("Before check_arrival()\n");
    printf("arrived_cnt: %d\n", arrived_cnt);
    printf("q_size: %d\n", q.size);

    // pass address to change original values not copies
    check_arrival(processes, n, time, &q, &arrived_cnt, &arrived);

    // TEST: show arrived and queue arrays
    // print arrived
    printf("After check_arrival()\n");
    printf("arrived_cnt: %d\n", arrived_cnt);
    printf("arrived:");
    for (int i = 0; i < arrived_cnt; i++) {
      printf(" [%d]=%d", i, arrived[i]);
    }
    printf("\n");
    // print queue
    printf("q.size: %d\n", q.size);
    printf("queue:");
    for (int i = 0; i < q.size; i++) {
      printf(" P%d", q.arr[i]);
    }
    printf("\n");

    // ------------------------------------------------------------------------
    // TODO: create a run_process fucntion, returns the id of the ran processes
    int ran_id;
    ran_id = run_process(&processes, &time, time_slice, &complete, &q);
    if (ran_id == -1) {
      fprintf(stderr, "run_process() FAILED to execute\n");
      exit(1);
    }
    // TEST: show ran process id and time
    printf("ran: P%d, time=%d\n", ran_id, time);

    // ------------------------------------------------------------------------
    // TODO: create an add to queue function push()
    push(processes, ran_id, n, &q);

    // TEST: print queue
    printf("After push()\n");
    printf("q.size: %d\n", q.size);
    printf("queue:");
    for (int i = 0; i < q.size; i++) {
      printf(" P%d", q.arr[i]);
    }
    printf("\n");

    // ------------------------------------------------------------------------
  */

  // run processes until all are complete
  do {
    // if not all arrived
    // else (if all processes have arrived,
    // run processes in queue until complete)
    if (arrived_cnt != n) {
      // check for arrivals (pass address to change original values not copies)
      check_arrival(processes, n, time, &q, &arrived_cnt, &arrived);

      // wait for processes if none have arrived
      // OR current process in queue is completed
      if (arrived_cnt == 0 || processes[q.arr[q.cur] - 1].completed != -1) {
        int next_arrival = time;
        // loop through processes
        for (int i = 0; i < n; i++) {
          // check if process has yet to arrive
          if (processes[i].arrival_time > time &&
              processes[i].remaining_time > 0) {
            // if process arrival is closer than current next_arrival
            // set next_arrival to process arrival_time
            if (next_arrival == time ||
                processes[i].arrival_time < next_arrival) {
              next_arrival = processes[i].arrival_time;
            }
          }
        }
        // set time to next_arrival to skip ahead
        time = next_arrival;
      } else {
        // run first process in queue
        ran_id = run_process(&processes, &time, time_slice, &complete, &q);

        // TEST: show ran process id and time after running
        // printf("ran: P%d, time=%d\n", ran_id, time);

        // check for new process arrivals
        check_arrival(processes, n, time, &q, &arrived_cnt, &arrived);

        // add ran process to back of queue
        push(processes, ran_id, n, &q);
      }
    } else {
      // run first process in queue
      ran_id = run_process(&processes, &time, time_slice, &complete, &q);

      // TEST: show ran process id and time after running
      // printf("ran: P%d, time=%d\n", ran_id, time);

      // add ran process to back of queue
      push(processes, ran_id, n, &q);
    }
  } while (complete < n);

  // print results
  for (int i = 0; i < n; i++) {
    printf("P%d completed at time %d\n", processes[i].id,
           processes[i].completed);
  }
}

void parse_array(char *input, int *arr) {
  // parse inputs and store in int array using sscanf
  int i = 0;
  char *cur = input;
  while (sscanf(cur, "%d", &arr[i]) == 1) {
    // move to next array index
    i++;
    // move to next value if cur is not a space or end of input
    while (*cur != ' ' && *cur != '\0')
      cur++;
    // if next value was end of input, break
    if (*cur == '\0')
      break;
    // skip space
    if (*cur == ' ')
      cur++;
  }
}

int main(void) {
  // GET USER INPUTS
  char input[MAX_INPUT_LENGTH];

  int process_num;
  printf("Enter the number of processes: ");
  scanf("%d%*c", &process_num);
  // %*c reads/drops '\n' character; prevents fgets below
  // from reading it instead of user input

  // TEST - process_num
  // printf("--process num: %d\n", process_num);

  int burst_times[process_num];
  printf("Enter the burst times for each process: ");
  fgets(input, MAX_INPUT_LENGTH, stdin); // reads whole input line

  parse_array(input, burst_times);

  // TEST - print burst_times array
  // for (int i = 0; i < process_num; i++) {
  //   printf("--burst_time[%d]: %d\n", i, burst_times[i]);
  // }

  int arrival_times[process_num];
  printf("Enter the arrival times for each process: ");
  fgets(input, MAX_INPUT_LENGTH, stdin);

  parse_array(input, arrival_times);

  // TEST - print arrival_times array
  // for (int i = 0; i < process_num; i++) {
  //   printf("--arrival_time[%d]: %d\n", i, arrival_times[i]);
  // }

  int time_slice;
  printf("Enter the time slice: ");
  scanf("%d", &time_slice);

  // TEST - time_slice
  // printf("--time_slice: %d\n", time_slice);

  // INITIALIZE PROCESSES
  Process processes[process_num];
  initialize_processes(processes, process_num, burst_times, arrival_times);

  // TEST - processes initialized
  // printf("ID: %d\n", processes[0].id);
  // printf("AT: %d\n", processes[0].arrival_time);
  // printf("BT: %d\n", processes[0].burst_time);
  // printf("RT: %d\n", processes[0].remaining_time);
  // printf("C: %d\n", processes[0].completed);

  // RUN RR SCHEDULER
  round_robin_scheduler(processes, process_num, time_slice);

  return 0;
}