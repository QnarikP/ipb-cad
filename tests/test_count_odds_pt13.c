/* PT13: odd counter with T from the command line, try a few T values */
#include <assert.h>
#include <stdio.h>

#define main pt13_main
#include "../exercises/2 - pthreads/exercises/pt13/solution_parallel.c"
#undef main

static long run_threads(int nthreads)
{
    T = nthreads;
    pthread_t th[64];
    void *status;
    for (long i = 0; i < T; i++)
        pthread_create(&th[i], NULL, count_odds, (void *)i);
    long total = 0;
    for (int i = 0; i < T; i++) {
        pthread_join(th[i], &status);
        total += (long)status;
    }
    return total;
}

int main(void)
{
    unsigned int s = 7;
    long expected = 0;
    for (long i = 0; i < 1000; i++) {
        GLOB_ARR[i] = rand_r(&s) % 100;
        if (GLOB_ARR[i] % 2) expected++;
    }
    GLOB_ARR[N - 1] = 1;   /* last element, checks the loop bound */
    expected++;

    int tests[] = {1, 3, 8};   /* 3 does not divide N */
    for (int k = 0; k < 3; k++)
        assert(run_threads(tests[k]) == expected);

    printf("count odds pt13: ok (%ld odds)\n", expected);
    return 0;
}
