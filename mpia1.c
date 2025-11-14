#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int rank, world_size;
    int N, H, V, T;
    int found = 0;
    int found_by_p = 0;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    if (argc != 5) {
        if (rank == 0) {
            printf("Usage: mpirun -np world_size a.out N H V T\n");
        }
        MPI_Finalize();
        return 1;
    }

    N = atoi(argv[1]);
    H = atoi(argv[2]);
    V = atoi(argv[3]);
    T = atoi(argv[4]);

    int data[N];
    int chunk = N / world_size;
    int data_of_p[chunk];
    if (rank == 0) {
        for (int i = 0; i < N; i++) {
            data[i] = rand() % H + 1;
        }
    }

    MPI_Scatter(data, chunk, MPI_INT, data_of_p, chunk, MPI_INT, 0, MPI_COMM_WORLD);

    for (int i = 0; i < chunk; i++) {
        usleep(T);
        if (data_of_p[i] == V) {
            found_by_p = 1;
        }
    }

    MPI_Reduce(&found_by_p, &found, 1, MPI_INT, MPI_LOR, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        if (found) {
            printf("yes\n");
        } else {
            printf("no\n");
        }
    }
    
    MPI_Finalize();

    return 0;
}
