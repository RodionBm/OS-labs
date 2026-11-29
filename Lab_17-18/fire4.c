/* fire4.c - four threads of one process share the same memory.
 * Both add to the same counter, a million times each, WITHOUT a lock.
 * Build: gcc -Wall -Wextra -pthread -o fire4 fire4.c
 * Run:   ./fire4
 */
#include <stdio.h>
#include <pthread.h>

#define N 1000000
long counter = 0;                       /* one variable, shared by all threads */

void *work(void *arg) {
    long id = (long)arg;
    printf("thread %ld sees counter = %ld\n", id, counter);
    for (int i = 0; i < N; i++)
        counter++;                      /* NOT atomic: read, add, write */
    return NULL;
}

int main(void) {
    pthread_t t[4];                     /* Array to hold 4 thread IDs */

    /* Create 4 threads */
    for (long i = 0; i < 4; i++) {
        pthread_create(&t[i], NULL, work, (void *)(i + 1));
    }

    /* Wait for all 4 threads to finish */
    for (int i = 0; i < 4; i++) {
        pthread_join(t[i], NULL);
    }

    printf("expected: %d\n", 4 * N);
    printf("counter: %ld (lost updates: the race)\n", counter);
    return 0;
}
