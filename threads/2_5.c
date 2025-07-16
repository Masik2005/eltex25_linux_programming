#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define THREAD_COUNT 5
#define ITERATIONS 100000

long global_sum = 0;
pthread_rwlock_t rwlock = PTHREAD_RWLOCK_INITIALIZER;
