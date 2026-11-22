/* PT23: isPrime against simple trial division */
#include <assert.h>
#include <stdio.h>

#define main pt23_main
#include "../exercises/2 - pthreads/exercises/pt_23/23a.c"
#undef main

static int slow_prime(unsigned long n)
{
    if (n < 2) return 0;
    for (unsigned long d = 2; d < n; d++)
        if (n % d == 0) return 0;
    return 1;
}

int main(void)
{
    /* isPrime prints the primes it finds, we don't need that here */
    if (!freopen("/dev/null", "w", stdout))
        return 1;

    for (unsigned long n = 0; n < 3000; n++)
        assert(isPrime(n) == slow_prime(n));

    /* the 100th prime is 541 */
    int count = 0;
    unsigned long n = 1, last = 0;
    while (count < 100) {
        if (isPrime(n)) { count++; last = n; }
        n++;
    }
    assert(last == 541);

    fprintf(stderr, "primes: ok\n");
    return 0;
}
