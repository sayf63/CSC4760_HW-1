/*
 * ring.c - MPI ring message passing
 *
 * Passes a single integer around a logical ring of processes in
 * MPI_COMM_WORLD.  The integer starts at 0 on process 0 and is
 * incremented by every process every time the token passes through.
 * The ring is traversed N times, where N is set at compile time via
 * the macro N_LAPS (default 3).
 *
 * Compile:
 *   mpicc -DN_LAPS=5 -o ring ring.c
 *   (omit -DN_LAPS to use the default of 3)
 *
 * Run:
 *   mpirun -n 4 ./ring
 */

#include <stdio.h>
#include <mpi.h>

#ifndef N_LAPS
#define N_LAPS 3
#endif

int main(int argc, char *argv[])
{
    int rank, size;
    int token;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /*
     * Each process's neighbours in the ring:
     *   left  (source) = (rank - 1 + size) % size
     *   right (dest)   = (rank + 1) % size
     */
    int left  = (rank - 1 + size) % size;
    int right = (rank + 1) % size;

    /*
     * We need N_LAPS * size steps total so that the token visits every
     * process N_LAPS times.  Process 0 is both the injector and the
     * final receiver, so it performs one extra send/recv compared with
     * the other processes.
     *
     * Strategy:
     *   - Process 0 seeds the token, then alternates recv/increment/send
     *     for (N_LAPS * size) iterations.  After the last recv it prints
     *     the final value.
     *   - Every other process loops forever doing recv/increment/send,
     *     but only for the messages that actually arrive (driven by
     *     process 0's loop count).
     *
     * Tag convention: we use tag 0 throughout; the ring topology makes
     * ordering unambiguous.
     */

    if (rank == 0) {
        /* Seed */
        token = 0;
        printf("[rank %d] seeding token = %d\n", rank, token);
        fflush(stdout);

        /* First send: kick the ring off */
        token++;                          /* rank 0's contribution, lap 1 */
        MPI_Send(&token, 1, MPI_INT, right, 0, MPI_COMM_WORLD);

        /* Now receive and re-send for each remaining lap */
        for (int lap = 1; lap <= N_LAPS; lap++) {
            MPI_Recv(&token, 1, MPI_INT, left, 0, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
            printf("[rank %d] lap %d complete, token = %d\n",
                   rank, lap, token);
            fflush(stdout);

            if (lap < N_LAPS) {
                token++;                  /* rank 0's contribution */
                MPI_Send(&token, 1, MPI_INT, right, 0, MPI_COMM_WORLD);
            }
        }

        printf("\n[rank 0] Final token value after %d lap(s) "
               "with %d process(es): %d\n",
               N_LAPS, size, token);
        printf("Expected: %d  (= N_LAPS * size = %d * %d)\n",
               N_LAPS * size, N_LAPS, size);

    } else {
        /*
         * Non-root processes: service N_LAPS passes of the token.
         * Each pass consists of one recv + increment + send.
         */
        for (int lap = 0; lap < N_LAPS; lap++) {
            MPI_Recv(&token, 1, MPI_INT, left, 0, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
            token++;
            printf("[rank %d] lap %d, token now = %d\n",
                   rank, lap + 1, token);
            fflush(stdout);
            MPI_Send(&token, 1, MPI_INT, right, 0, MPI_COMM_WORLD);
        }
    }

    MPI_Finalize();
    return 0;
}
