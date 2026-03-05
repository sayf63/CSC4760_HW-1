#include <mpi.h>
#include <iostream>
#include <vector>

#if !defined(N)
#define N 1024 // vector size
#endif

using namespace std;

double treed_reduction(double process_sum, int rank, int num_procs) {
    int step = 1;
    while (step < num_procs) {
        if (rank % (2 * step) == 0) {
            if (rank + step < num_procs) {
                double recv_sum;
                MPI_Recv((void *)&recv_sum, 1, MPI_DOUBLE, rank + step, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                process_sum += recv_sum;
            }
        } else {
            int dest = rank - step;
            MPI_Send((void *)&process_sum, 1, MPI_DOUBLE, dest, 0, MPI_COMM_WORLD);
            break;
        }

        step *= 2;
    }

    return process_sum;
}

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int rank;
    int num_procs;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    int chunk = N / num_procs;
    int remainder = N % num_procs;
    int offset = remainder;

    if (rank < remainder) {
        chunk += 1;
        offset = rank;
    }

    int start = rank * (N / num_procs) + offset;

    vector<double> A;
    vector<double> B;
    vector<double> results;
    double sum = 0;

    for (int i = 0; i < chunk; i++) {
        int global_i = start + i;
        A.push_back(global_i + 1);
        B.push_back(1.0);
        double quick_sum = A[i] * B[i];
        results.push_back(quick_sum);
        sum += quick_sum;
    }

    double total_sum = treed_reduction(sum, rank, num_procs);
    if (rank == 0) {
        cout << "Dot Product: " << total_sum << endl;
    }

    MPI_Finalize();
    return 0;
}