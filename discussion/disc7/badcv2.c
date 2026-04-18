/* Another bad implementation of condition variable.
 * TASK: You may not see some possible outputs immediately.
 *
 * In this implementation, we attempt to simulate a behavior where the waiter
 * thread checks the 'done' variable before the signaler thread has set it to 1.
 *
 * This is achieved by introducing delays, specifically:
 * 1. Delay in the signaler thread to set 'done' after a waiter's initial check.
 * so waiter will not even see done is 1.
 * 2. Additional delay for the waiter to go to sleep after signaler signals. If
 * signaler signals too early, the waiter thread might miss the signal entirely.
 * This situation can lead to indefinite waiting.
 *
 */

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t c = PTHREAD_COND_INITIALIZER;
int done = 0;

void *thread_waiter() {
  pthread_mutex_lock(&m);
  printf("waiter: I got the lock. done=%d\n", done);
  // NOTE:
  // can hang up if goes inside if statement then the signaler
  // function runs after already past if, since there is no lock
  // in the signaler
  if (done == 0) {
    printf("waiter: I just checked done variable.done=%d\n", done);
    sleep(5);
    printf("waiter: Im releasing the lock temporarily and going to sleep. \n");
    pthread_cond_wait(&c, &m); // wait function releases the lock automatically
                               // and try to reqcquire it when waking up
    printf("waiter: I woke up and acquired the lock automatically.done=%d\n",
           done);
  }

  pthread_mutex_unlock(&m);
  printf("waiter: I released the lock. done=%d\n", done);
  return NULL;
}

void *thread_signaler() {
  sleep(2);
  done = 1;
  printf("signaler: I set done.\n");
  pthread_cond_signal(&c);
  printf("signaler: I signaled the waiting thread if any.\n");
  return NULL;
}

int main() {
  printf("main:start\n");
  pthread_t thread1, thread2;

  pthread_create(&thread2, NULL, thread_waiter, NULL);
  pthread_create(&thread1, NULL, thread_signaler, NULL);

  pthread_join(thread1, NULL);
  pthread_join(thread2, NULL);
  printf("main:end\n");

  return 0;
}
