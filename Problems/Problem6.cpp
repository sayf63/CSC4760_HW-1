#include <mpi.h>
#include <iostream>
#include <vector>

using namespace std;

int main(int argc, char **argv) {
    int rank;
    int size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int local_val1 = rank + 1;
    int sum = 0;

    printf("PART 1!:\nRank %d: local value = %d\n", rank, local_val1);

    MPI_Reduce(&local_val1, &sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        cout << "Rank 0: reduced sum = " << sum << "\n";
    }

    MPI_Bcast(&sum, 1, MPI_INT, 0, MPI_COMM_WORLD);
    cout << "Rank " << rank << ": final sum after Bcast = " << sum << "\n";

    int local_val2 = rank * 2;
    vector<int> gathered;

    if (rank == 0) {
        gathered.resize(size);
    }

    cout << "Part 2:\n";
    cout << "Rank " << rank << ": local value = " << local_val2 << "\n";

    MPI_Gather(&local_val2, 1, MPI_INT, gathered.data(), 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        cout << "Rank 0: gathered array = ";
        for (int i = 0; i < size; i++) {
            cout << gathered[i] << " ";
        }
        cout << "\n";
    }

    if (rank != 0) {
        gathered.resize(size);
    }

    MPI_Bcast(gathered.data(), size, MPI_INT, 0, MPI_COMM_WORLD);

    cout << "Rank " << rank << ": full array after Bcast = ";
    for (int i = 0; i < size; i++) {
        cout << gathered[i] << " ";
    }

    cout << "\n";
    cout << "PART 3:\n";

    vector<int> send_buff(size);
    vector<int> recv_buff(size);

    for (int i = 0; i < size; i++) {
        send_buff[i] = rank * 10 + i;
    }

    cout << "Rank " << rank << ": send buffer = ";
    for (int i = 0; i < size; i++) {
        cout << send_buff[i] << " ";
    }

    cout << "\n";

    MPI_Alltoall(send_buff.data(), 1, MPI_INT, recv_buff.data(), 1, MPI_INT, MPI_COMM_WORLD);

    cout << "Rank " << rank << ": recv buffer = ";
    for (int i = 0; i < size; i++) {
        cout << recv_buff[i] << " ";
    }

    cout << "\n";

    for (int s = 0; s < size; s++) {
        cout << "Rank " << rank << ": received " << recv_buff[s] << " from Rank " << s << "\n";
    }

    MPI_Finalize();
    return 0;
}