// parallel_dot.cpp
// Compile : mpic++ -O2 -o parallel_dot parallel_dot.cpp
// Run     : mpirun -np 4 ./parallel_dot

#include <mpi.h>
#include <iostream>
#include <vector>
#include <cmath>

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // ----- Problem setup ---------------------------------------------------
    const int N   = 16;        // total vector length (divisible by num procs)
    const int chunk = N / size; // elements per process

    // Process 0 owns and prints the full vectors
    std::vector<double> A, B;
    if (rank == 0) {
        A.resize(N);
        B.resize(N);
        for (int i = 0; i < N; i++) {
            A[i] = i + 1.0;         // 1, 2, ..., N
            B[i] = (double)(N - i); // N, N-1, ..., 1
        }
        std::cout << "Vector A: [";
        for (int i = 0; i < N; i++) std::cout << A[i] << (i<N-1?", ":"");
        std::cout << "]\n";
        std::cout << "Vector B: [";
        for (int i = 0; i < N; i++) std::cout << B[i] << (i<N-1?", ":"");
        std::cout << "]\n\n";
    }

    // ----- Distribute chunks -----------------------------------------------
    std::vector<double> localA(chunk), localB(chunk);
    MPI_Scatter(A.data(), chunk, MPI_DOUBLE,
                localA.data(), chunk, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Scatter(B.data(), chunk, MPI_DOUBLE,
                localB.data(), chunk, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // ----- Each process: element-wise multiply, then sum its chunk ---------
    double localSum = 0.0;
    for (int i = 0; i < chunk; i++)
        localSum += localA[i] * localB[i];

    std::cout << "[P" << rank << "] indices "
              << rank*chunk << ".." << rank*chunk+chunk-1
              << "  =>  partial sum = " << localSum << "\n";

    // ----- Manual tree reduction -------------------------------------------
    // stride=1 : odd  ranks → even ranks
    // stride=2 : ranks 2,6,... → ranks 0,4,...
    // stride=4 : rank  4 → rank 0    (for 8-proc example)
    // ...
    for (int stride = 1; stride < size; stride *= 2) {
        if (rank % (2 * stride) == 0) {
            // Receive from the partner above (if it exists)
            int src = rank + stride;
            if (src < size) {
                double incoming;
                MPI_Recv(&incoming, 1, MPI_DOUBLE, src, 0,
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                localSum += incoming;
                std::cout << "[P" << rank << "] tree-recv from P" << src
                          << "  => running sum = " << localSum << "\n";
            }
        } else {
            // Send to the partner below and exit the loop
            int dst = rank - stride;
            std::cout << "[P" << rank << "] tree-send " << localSum
                      << " -> P" << dst << "\n";
            MPI_Send(&localSum, 1, MPI_DOUBLE, dst, 0, MPI_COMM_WORLD);
            break; // this process is finished
        }
    }

    // ----- Process 0 prints the final result ------------------------------
    if (rank == 0) {
        // Quick sequential check
        double expected = 0.0;
        for (int i = 0; i < N; i++)
            expected += (i + 1.0) * (double)(N - i);

        std::cout << "\n================================================\n";
        std::cout << "Final dot product (sum of A[i]*B[i])  = " << localSum << "\n";
        std::cout << "Sequential verification               = " << expected  << "\n";
        std::cout << (std::fabs(localSum - expected) < 1e-9
                      ? "Result: CORRECT" : "Result: MISMATCH")  << "\n";
        std::cout << "================================================\n";
    }

    MPI_Finalize();
    return 0;
}