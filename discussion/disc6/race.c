#include <pthread.h>
#include <stdio.h>

int counter = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; // init mutex

void *inc(void *arg) {
  int thread_id = *((int *)arg);
  printf("Thread %d running, counter = %d\n", thread_id, counter);

  /* If by any chance, you see perfect output 50K, increase number of
   * iterations. If the inc function takes longer to complete, this will
   * increases the chances of one thread being context switched
   */

  for (int i = 0; i < 10000; i++) {
    pthread_mutex_lock(&mutex);   // mutex lock
    counter += 1;                 // critical section
    pthread_mutex_unlock(&mutex); // mutex unlock
    // crit sec is were all threads working on a shared variable
  }

  printf("Thread %d done, counter = %d\n", thread_id, counter);
  pthread_exit(NULL);
}

int main() {
  pthread_t tid[5];

  for (int i = 0; i < 5; i++) {
    pthread_create(&tid[i], NULL, inc, &tid[i]);
  }

  for (int i = 0; i < 5; i++) {
    pthread_join(tid[i], NULL);
  }

  printf("Final counter value = %d\n", counter);
  pthread_mutex_destroy(&mutex); // destroy mutex
  return 0;
}
