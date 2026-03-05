#include <mpi.h>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdio>


using namespace std;

#define RING_ROUNDS 3

void round_robin(int rank, int num_procs) {
    int value;
    int rank_next = (rank + 1) % num_procs;
    int rank_prev = rank == 0 ? num_procs - 1 : rank - 1;
    MPI_Status status;

    if (num_procs == 1) {
        value = 0;
        for (int round = 0; round < RING_ROUNDS; ++round) {
            value += 1;
            printf("%d: round %d value=%d\n", rank, round, value);
        }
        return;
    }

    if (rank == 0) {
        value = 0;
    }

    for (int round = 0; round < RING_ROUNDS; ++round) {
        if (rank == 0) {
            value += 1;
            printf("%d: round %d sending %d to %d\n", rank, round, value, rank_next);
            MPI_Send((void *)&value, 1, MPI_INT, rank_next, 0, MPI_COMM_WORLD);

            MPI_Recv((void *)&value, 1, MPI_INT, rank_prev, 0, MPI_COMM_WORLD, &status);
            printf("%d: round %d received %d from %d\n", rank, round, value, rank_prev);
        } else {
            MPI_Recv((void *)&value, 1, MPI_INT, rank_prev, 0, MPI_COMM_WORLD, &status);
            printf("%d: round %d received %d from %d\n", rank, round, value, rank_prev);
            value += 1;
            printf("%d: round %d sending %d to %d\n", rank, round, value, rank_next);
            MPI_Send((void *)&value, 1, MPI_INT, rank_next, 0, MPI_COMM_WORLD);
        }
    }

    if (rank == 0) {
        printf("%d: finished %d rounds, final value=%d\n", rank, RING_ROUNDS, value);
    }
}


 int main(int argc, char** argv){

    int num_procs;
    int ranks;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
    MPI_Comm_rank(MPI_COMM_WORLD, &ranks);
    printf("%d: hello (p=%d)\n", ranks, num_procs);
    round_robin(ranks, num_procs);
    printf("%d: finished round_robin\n", ranks);

    MPI_Finalize();
    return 0;
 }