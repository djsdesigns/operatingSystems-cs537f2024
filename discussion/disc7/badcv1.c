
/* This is a bad implementation of condition variable.
 * TASK: Rerun the code until you see, signaler signals first then waiter keeps
 * waiting indefinitely. It might happen, it will print 'going too sleep' but
 * signaler will signal first before even waiter calls wait.
 */

#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t c = PTHREAD_COND_INITIALIZER;

void *thread_waiter() {
  pthread_mutex_lock(&m);
  printf("waiter: I got the lock.\n");

  printf("waiter: Im releasing the lock temporarily and going to sleep.\n");
  pthread_cond_wait(&c, &m); // wait function releases the lock automatically
                             // and try to reqcquire it when waking up
  printf("waiter: I woke up and acquired the lock automatically.\n");

  pthread_mutex_unlock(&m);
  printf("waiter: I released the lock.\n");
  return NULL;
}

void *thread_signaler() {
  // NOTE:
  // gets stuck bc this can signal before the waiter
  // starts waiting for the signal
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
