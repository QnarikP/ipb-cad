/*
sendcnt = 1; recvcnt = 1; root = 0;
MPI_Scatter(sendbuf, sendcnt, MPI_INT, &recvbuf, recvcnt, MPI_INT, root, MPI_COMM_WORLD);
MPI_Reduce(MPI_IN_PLACE, &sendrecvbuf, count=1, MPI_INT, MPI_MAX, root, MPI_COMM_WORLD);
MPI_Reduce(&sendbuf, &recvbuf, count=1, MPI_2INT, MPI_MAXLOC, root, MPI_COMM_WORLD);
*/
/*
MPI10_collatz_collective (variants of MPI04d with collective functions) (on-class)
Develop solutions, based on collective communication for the following variants of 
exercise MPI04d (note: each variant is independent from the others)
e) The smallest number of convergence steps (and its rank), and the smallest time 
spent (and its rank), is learned by the master in one single operation. Hint: use 
MPI_Reduce with MPI_MINLOC
*/
#include <stdio.h>
#include <stdlib.h> // srandom, random
#include <time.h> // time
#include <unistd.h> // getpid
#include <limits.h> // LONG_MAX
#include <mpi.h>

typedef struct {long val; int rank;} step_loc_t;

typedef struct {
    double val;
    int rank;
} time_loc_t;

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
 return(steps);
}

typedef struct {
    long steps;
    double duration;
} message_t;

#define MINSIZE (sizeof(message_t))

int main(int argc, char *argv[])
{
 int numtasks, rank;
 message_t buffer;
 const int root = 0;
 double start, finish, duration;

 MPI_Init(&argc,&argv);
 MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
 MPI_Comm_rank(MPI_COMM_WORLD, &rank);
 start = MPI_Wtime();

 if (numtasks < 2) { // at least one worker is needed
     if (rank == 0) fprintf(stderr, "Run with at least 2 tasks\n");
     MPI_Finalize();
     return(1);
 }
 long steps = proveCollatz(rank);
 finish = MPI_Wtime();
 duration = finish - start;


 step_loc_t send_steps = { steps, rank };
 step_loc_t recv_steps = { 0, -1 };

 time_loc_t send_time = { duration, rank };
 time_loc_t recv_time = { 0.0, -1 };
 MPI_Reduce(&send_steps, &recv_steps, 1, MPI_LONG_INT, MPI_MINLOC, root, MPI_COMM_WORLD);
 MPI_Reduce(&send_time, &recv_time, 1, MPI_DOUBLE_INT, MPI_MINLOC, root, MPI_COMM_WORLD);
 
 if (rank == root) {
    if (recv_steps.val < 0) {
        printf("Task 0: smallest steps is %ld (overflow) from rank %d\n",
               recv_steps.val, recv_steps.rank);
    } else {
        printf("Task 0: smallest steps = %ld (rank %d)\n",
               recv_steps.val, recv_steps.rank);
    }
    printf("Task 0: smallest time  = %e s (rank %d)\n",
           recv_time.val, recv_time.rank);
}
 
 MPI_Finalize();
 return(0);
}
