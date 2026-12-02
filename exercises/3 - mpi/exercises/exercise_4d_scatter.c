/*
sendcnt = 1; recvcnt = 1; root = 0;
MPI_Scatter(sendbuf, sendcnt, MPI_INT, &recvbuf, recvcnt, MPI_INT, root, MPI_COMM_WORLD);
*/

#include <stdio.h>
#include <stdlib.h> // srandom, random
#include <time.h> // time
#include <unistd.h> // getpid
#include <limits.h> // LONG_MAX
#include <mpi.h>

long proveCollatz(int rank)
{
 long p, pbak, steps=0;

 srandom((unsigned)rank*73856093U ^ (unsigned)time(NULL) ^ (unsigned)getpid()); // ensure a different seed per run
 do {pbak=p=random();} while (p==0); // ensure initial random is not zero

 while (p != 1) {
    if (p % 2 == 0) p = p / 2;
    else {
        if (p > (LONG_MAX - 1) / 3) {
            printf("task %d: OVERFLOW for %ld after %ld steps\n", rank, pbak, steps);
            return(-1); // signal overflow to the master
        }
        else
            p = 3*p + 1;
    }
    steps++;
 }
 // printf("task %d: %ld converged in %ld steps\n", rank, pbak, steps);
 return(steps);
}

typedef struct {
    long steps;
    double duration;
} message_t;

#define MAXSIZE (sizeof(message_t))

int main(int argc, char *argv[])
{
 int numtasks, rank;
 message_t buffer;

 MPI_Init(&argc,&argv);
 MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
 MPI_Comm_rank(MPI_COMM_WORLD, &rank);

 if (numtasks < 2) { // at least one worker is needed
     if (rank == 0) fprintf(stderr, "Run with at least 2 tasks\n");
     MPI_Finalize();
     return(1);
 }
 
 if (rank == 0) {
     int source, r; MPI_Status status;
     for (r=1; r<numtasks; r++) {
        // receive the number of steps and time spent from any source
        MPI_Recv(&buffer, MAXSIZE, MPI_BYTE, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &status);
        source=status.MPI_SOURCE;
        if (buffer.steps < 0)
            printf("Task 0: worker %d overflowed (%e seconds)\n", source, buffer.duration);
        else    
            printf("Task 0 received (%ld steps, %e seconds) from worker %d\n", buffer.steps, buffer.duration, source);
    }
 } 
 else {
     double start, finish;
     start=MPI_Wtime();
     buffer.steps=proveCollatz(rank);
     finish=MPI_Wtime();
     buffer.duration=finish-start;
     // send the number of steps and time spent
     MPI_Send(&buffer, MAXSIZE, MPI_BYTE, 0, 0, MPI_COMM_WORLD);
     /*
sendcnt = 1; recvcnt = 1; root = 0;
MPI_Scatter(sendbuf, sendcnt, MPI_INT, &recvbuf, recvcnt, MPI_INT, root, MPI_COMM_WORLD);
*/
 }
 
 MPI_Finalize();
 return(0);
}
