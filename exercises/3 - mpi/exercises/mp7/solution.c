#include <stdio.h>
#include <stdlib.h> // malloc, qsort
#include <mpi.h>
#include <bool.h>

#define P 100

bool isPrime(unsigned long n)
{
    if (n == 2 || n == 3) return true;

    if (n <= 1 || n % 2 == 0 || n % 3 == 0) return false;

    for (unsigned long i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0)  return false;

    return true;
}

int compare_primes(const void *a, const void *b)
{
    if (*(unsigned long*)a < *(unsigned long*)b) return(-1);
    else if (*(unsigned long*)a > *(unsigned long*)b) return(1);
    else return(0);
}

int main(int argc, char **argv)
{
 
 int numtasks, rank;

 MPI_Init(&argc,&argv);
 MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
 MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  
 if (numtasks < 2) { // at least one worker is needed
     if (rank == 0) fprintf(stderr, "Run with at least 2 tasks\n");
     MPI_Finalize();
     return(1);
 }
 
 if (rank == 0) {
    int pr_number;
    int numworkers=numtasks-1;
    int p_vector[P+numworkers-1];
    int p_idx=0;
    MPI_Status status;
    int n=1;

    while (1){
        MPI_Recv(&pr_number, int count=1, MPI_INT, int source=MPI_ANY_SOURCE, int tag=0, MPI_COMM_WORLD, &status);

        if (pr_number !=0) p_vector[p_idx++]=pr_number;
        if (p_idx >= P) {
            candidate=0;
            finished++;
        }
        else candidate=n++;
        MPI_Send(&candidate, count, MPI_INT, int dest=status.source, tag, MPI_COMM_WORLD);

    }

 }

 else {
    while (1){
        /*
         dest: for send routines; indicates the process where a message 
should be delivered; specified as the rank of the receiving process
        
        source: for receive routines; indicates the originating process of 
the message; specified as the rank of the sending process; may 
be set to MPI_ANY_SOURCE to receive a message from any task
        
        tag: arbitrary non-negative integer assigned by the programmer to 
uniquely identify a message; send and receive operations should 
match message tags; for a receive operation, MPI_ANY_TAG can 
be used to receive any message regardless of its tag; 
*/
        dest=0; out_integer=0;count=1;tag=1;
        int pr_number=0;
        int source=0;
        // MPI_Status status;
        MPI_Send(&pr_number, count, MPI_INT, dest, tag, MPI_COMM_WORLD);
        // MPI_Recv(&pr_number,count, MPI_INT, source, tag, MPI_COMM_WORLD, &status);
        MPI_Recv(&pr_number, count, MPI_INT, source, tag, MPI_COMM_WORLD, NULL);

        if (pr_number==0) break;

        if (!isPrime(pr_number)) pr_number=0;
         
    }

     }

 }
 
 MPI_Finalize();
 return(0);
}
