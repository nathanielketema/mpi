#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int rank, world_size;
    int N, H;
    int global_sum, global_max, global_min;
    int sum, max, min;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    if (rank == 0) {
        if (argc != 3) {
            N = 10;
            H = 5;
        } else {
            N = atoi(argv[1]);
            H = atoi(argv[2]);
        }
    }
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&H, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int personal_data[N];
    int big_data[N * world_size];

    srand(rank);

    for (int i = 0; i < N; i++) {
        personal_data[i] = rand() % H + 1;
    }

    MPI_Gather(personal_data, N, MPI_INT, big_data, N, MPI_INT, 0, MPI_COMM_WORLD);

    MPI_Bcast(big_data, N * world_size, MPI_INT, 0, MPI_COMM_WORLD);

    sum = 0;
    max = big_data[rank];
    min = big_data[rank];
    for (int i = rank; i < N * world_size; i += world_size) {
        sum += big_data[i];
        if (big_data[i] > max) {
            max = big_data[i];
        }
        if (big_data[i] < min) {
            min = big_data[i];
        }
    }

    MPI_Reduce(&sum, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&max, &global_max, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);
    MPI_Reduce(&min, &global_min, 1, MPI_INT, MPI_MIN, 0, MPI_COMM_WORLD);


    if (rank == 0) {
        printf("Sum: %d\nMax: %d\nMin: %d\n", global_sum, global_max, global_min);
    }
    
    MPI_Finalize();

    return 0;
}
