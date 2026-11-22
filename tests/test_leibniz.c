/* PT10: check the cyclic Leibniz pi against a plain serial sum */
#include <assert.h>
#include <math.h>
#include <stdio.h>

#define main pt10_main
#include "../exercises/2 - pthreads/exercises/pt10/solution_parallel.c"
#undef main

int main(void)
{
    /* first terms of the series: 4, -4/3, 4/5 */
    assert(fabs(sum(0) - 4.0) < 1e-12);
    assert(fabs(sum(1) + 4.0 / 3.0) < 1e-12);
    assert(fabs(sum(2) - 0.8) < 1e-12);

    double serial = 0;
    for (int k = 0; k < K; k++)
        serial += sum(k);

    pthread_t th[W];
    for (long t = 0; t < W; t++)
        pthread_create(&th[t], NULL, worker, (void *)t);
    for (int t = 0; t < W; t++)
        pthread_join(th[t], NULL);

    double par = 0;
    for (int t = 0; t < W; t++)
        par += partial[t];

    /* same terms, only the order of the additions changes */
    assert(fabs(par - serial) < 1e-9);
    assert(fabs(par - M_PI) < 1e-5);

    printf("leibniz: ok (pi = %.10f)\n", par);
    return 0;
}
