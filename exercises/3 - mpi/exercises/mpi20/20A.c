/*
MPI20 (distributed guess of a random number) (on-class)
Reconsider the scenario of problem MPI2*. Develop alternative solutions in which 
task 0 uses a collective operation to propagate to all tasks the random to be guessed, 
and also becomes a guesser. Implement the following variants using appropriate 
collective operations: a) all tasks will know if at least one task as guessed, though it 
won't be possible to know the ranks of guesser(s);
*/
#include <stdio.h>
#include <stdlib.h> // srandom, random
#include <time.h> // time
#include <mpi.h>

//#define MAX_RANDOM 214748364
#define MAX_RANDOM 10
// cannot be more than RAND_MAX ( = 2^31-1 = 2147483647 )

#define TAG_MASTER_RANDOM 0
#define TAG_WORKER_GUESSED 1

int main(int argc, char *argv[])
{
 int numtasks, rank;
 int master_random, worker_random; 

 MPI_Init(&argc,&argv);
 MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
 MPI_Comm_rank(MPI_COMM_WORLD, &rank);

 srandom(time(NULL)^rank);  // for reproducibility use srandom(rank);

 if (rank == 0) {
     master_random=random()%MAX_RANDOM;
     printf("Task 0: master_random = %d\n", master_random);
    }         

     // send master random to all other tasks
    //  for (int r=1; r<numtasks; r++)
    //      MPI_Send(&master_random, 1, MPI_INT, r, TAG_MASTER_RANDOM, MPI_COMM_WORLD);
    // if (rank == 0) {
MPI_Bcast(&master_random, 1, MPI_INT, 0, MPI_COMM_WORLD);
    // }
 
 // receive random number from master task
//  if (rank>0) {
// and the rank 0 should recv it as well
    // we dont need recv from MPI_Bcast ?
    //  MPI_Recv(&master_random, 1, MPI_INT, 0, TAG_MASTER_RANDOM, MPI_COMM_WORLD, MPI_STATUS_IGNORE);    
printf("Task %d: received master_random %d\n", rank,  master_random);
//  }
 
 // guess the number
 while (1) {
     int guessed; int result;
     worker_random=random()%MAX_RANDOM;
     guessed = (worker_random == master_random ? 1 : 0);
     if (guessed) {
         printf("Task %d: guessed\n", rank);
        //  for (int r=0; r<numtasks; r++) {
            //  if (r != rank)
              
                //  MPI_Send(NULL, 0, MPI_BYTE, r, TAG_WORKER_GUESSED, MPI_COMM_WORLD);
        //  }
        //  break;
     }
    MPI_Allreduce(&guessed, &result, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);

    //  MPI_Status status;
     // don't block; just check if someon guessed
    //  MPI_Iprobe(MPI_ANY_SOURCE, TAG_WORKER_GUESSED, MPI_COMM_WORLD, &guessed, &status);
    if (result > 0) {
        printf("Task %d: learned that %d task(s) guessed\n", rank, result);
        break;
    }
 }

 MPI_Finalize();
 return(0);
}
