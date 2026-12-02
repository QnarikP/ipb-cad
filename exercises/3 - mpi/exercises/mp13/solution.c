/*
Tₙ = n(n+1)/2. For n = 0, 1, 2, 3, 4, … that gives 0, 1, 3, 6, 10, 15, …
Logic for threads was:
main created W worker threads.
Each thread computed its own slice of the n values, using either a block split or a cyclic split.
Each thread wrote its results directly into a shared global array T[N].
main waited with join, then printed the array. It was already in order, because T[n] sits at index n.
*/

/*
MPI should:
main creates W processes
    recives them from processes
    storing them in a vactor
    sort
    print
each rank will compute its own slice of n 
*/

// #include <stdio.h>
// #include <pthread.h>

// #define N 10
// #define W 11

// unsigned long GLOBAL_triangulars[N];

// //should be the process now
// void *aThread(void *arg)
// {
//  unsigned long tid=(unsigned long)arg;
//  unsigned int n;
 
//  for (n=tid; n<N; n+=W) {
//      GLOBAL_triangulars[n] = n*(n+1)/2;
//  }
//  pthread_exit(NULL);
// }

// int main(int argc, char *argv[])
// {
// //  pthread_t threads[W];
//  unsigned long t;
//  unsigned int n;
 
//  // Create the worker threads
//  for(t=0;t<W;t++)     
//     //  pthread_create(&threads[t], NULL, aThread, (void *)t);

//  // Wait for the worker threads
//  for(t=0; t<W; t++)
//      pthread_join(threads[t], NULL);
 
//  // Show triangular sequence
//  for (n=0; n<N; n++)
//      printf("T_%u = %lu\n", n, GLOBAL_triangulars[n]);

//  pthread_exit(NULL); 
// }

#include <stido.h>
#include <stdlib.h>
#include <mpi.h>


main{
    unsigned long* arrayTriangulars:

    MPI_Init(&argc, &argv);
    MPI
}