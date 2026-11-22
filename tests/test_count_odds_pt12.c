/* PT12: threaded odd counter (fixed T) against a known vector */
#include <assert.h>
#include <stdio.h>
#include <time.h>

#define main pt12_main
#include "../exercises/2 - pthreads/exercises/pt12/solution_parallel.c"
#undef main

static long serial_count(void)
{
    long c = 0;
    for (long i = 0; i < N; i++)
        if (GLOB_ARR[i] % 2 != 0)
            c++;
    return c;
}

static long run_threads(void)
{
    pthread_t th[T];
    for (long i = 0; i < T; i++)
        pthread_create(&th[i], NULL, count_odds, (void *)i);
    long total = 0;
    for (int i = 0; i < T; i++) {
        pthread_join(th[i], NULL);
        total += GLOB_SUM_ARR[i];
    }
    return total;
}

int main(void)
{
    /* the array is huge, so only touch the start and the very end;
       everything else stays 0 (even) */
    unsigned int s = 42;
    long expected = 0;
    for (long i = 0; i < 1000; i++) {
        GLOB_ARR[i] = rand_r(&s) % 100;
        if (GLOB_ARR[i] % 2) expected++;
    }
    GLOB_ARR[N - 1] = 7;
    GLOB_ARR[N - 2] = 3;
    expected += 2;

    long seq = serial_count();
    assert(seq == expected);
    assert(run_threads() == seq);

    printf("count odds pt12: ok (%ld odds, %d threads)\n", seq, T);
    return 0;
}
