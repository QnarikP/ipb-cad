/*
MPI20 b) variant of a), where the ranks of the guessers will be known.
In either variant, all tasks exit gracefully (not with MPI_Abort)
after knowing that someone has guessed.
*/
#include <stdio.h>
#include <stdlib.h> // srandom, random
#include <time.h>   // time
#include <mpi.h>

#define MAX_RANDOM 10
// cannot be more than RAND_MAX ( = 2^31-1 = 2147483647 )

int main(int argc, char *argv[])
{
    int numtasks, rank;
    int master_random, worker_random;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int guessed_by[numtasks];   // guessed_by[r] == 1  ->  rank r guessed

    srandom(time(NULL) ^ rank);  // for reproducibility use srandom(rank);

    // only task 0 picks the number
    if (rank == 0) {
        master_random = random() % MAX_RANDOM;
        printf("Task 0: master_random = %d\n", master_random);
    }

    // collective: ALL tasks call it; root (0) sends, the others receive
    MPI_Bcast(&master_random, 1, MPI_INT, 0, MPI_COMM_WORLD);
    printf("Task %d: received master_random %d\n", rank, master_random);

    // every task (task 0 included) guesses, one round at a time
    while (1) {
        int guessed;
        int result = 0;

        worker_random = random() % MAX_RANDOM;
        guessed = (worker_random == master_random ? 1 : 0);
        if (guessed)
            printf("Task %d: guessed\n", rank);

        // collective: every task sends its 0/1,
        // every task receives the whole array (position = rank)
        MPI_Allgather(&guessed, 1, MPI_INT,
                      guessed_by, 1, MPI_INT,
                      MPI_COMM_WORLD);

        // same array on every task -> same result -> all exit in the same round
        for (int i = 0; i < numtasks; i++)
            result += guessed_by[i];

        if (result > 0) {
            for (int i = 0; i < numtasks; i++) {
                if (guessed_by[i])
                    printf("Task %d: learned that Task %d guessed\n", rank, i);
            }
            break;
        }
    }

    MPI_Finalize();
    return 0;
}