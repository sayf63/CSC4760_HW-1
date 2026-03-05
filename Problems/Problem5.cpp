#include <mpi.h>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdio>


using namespace std;

#define Q_VALUE 3  

void do_splits(int world_rank, int world_size) {
    const int Q = Q_VALUE;

    if(Q <1){
        if (world_rank == 0) {
            cerr << "Error: Q must be at least 1." << endl;
        }
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        exit(EXIT_FAILURE);
    }

    if (world_size % Q != 0) {
        if (world_rank == 0) {
            cerr << "Error: world_size must be divisible by Q." << endl;
        }
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
        exit(EXIT_FAILURE);
    }

    int P = world_size / Q;

    int color_div = world_rank / Q;
    int key_div = world_rank;

    MPI_Comm comm_div;
    MPI_Comm_split(MPI_COMM_WORLD, color_div, key_div, &comm_div);

    int div_rank, div_size;
    MPI_Comm_rank(comm_div, &div_rank);
    MPI_Comm_size(comm_div, &div_size);


    int color_mod = world_rank % Q;
    int key_mod = world_rank;

    MPI_Comm comm_mod;
    MPI_Comm_split(MPI_COMM_WORLD, color_mod, key_mod, &comm_mod);

    int mod_rank, mod_size;
    MPI_Comm_rank(comm_mod, &mod_rank);
    MPI_Comm_size(comm_mod, &mod_size);



    MPI_Barrier(MPI_COMM_WORLD);
    for (int r = 0; r < world_size; r++) {
        if (r == world_rank) {
            printf("World rank %d: div_rank=%d, div_size=%d, mod_rank=%d, mod_size=%d\n",
                   world_rank, div_rank, div_size, mod_rank, mod_size);
        }
        MPI_Barrier(MPI_COMM_WORLD);
    }

    MPI_Comm_free(&comm_div);
    MPI_Comm_free(&comm_mod);
}


 int main(int argc, char** argv){

    int num_procs;
    int ranks;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
    MPI_Comm_rank(MPI_COMM_WORLD, &ranks);
    printf("%d: hello (p=%d)\n", ranks, num_procs);
    do_splits(ranks, num_procs);
    printf("%d: finished do_splits\n", ranks);

    MPI_Finalize();
    return 0;
 }