#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 4) {
        if (rank == 0) {
            fprintf(stderr, "Run with exactly 4 processes (mpirun -np 4).\n");
        }
        MPI_Finalize();
        return 1;
    }

    int matrix[4][4];
    int row[4];
    int row_sum = 0;
    int all_sums[4];

    // i. Process 0 initializes the 4x4 matrix
    if (rank == 0) {
        int val = 1;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                matrix[i][j] = val++;
            }
        }
    }

    // ii. Distribute one row (4 ints) to each process
    MPI_Scatter(
        matrix,   // sendbuf (used on root rank 0; row-major in C)
        4,        // sendcount: elements sent to each process
        MPI_INT,  // sendtype
        row,      // recvbuf: local 4-element row buffer
        4,        // recvcount: elements received by each process
        MPI_INT,  // recvtype
        0,        // root rank
        MPI_COMM_WORLD
    );

    // iii. Each process computes the sum of its assigned row
    for (int j = 0; j < 4; j++) {
        row_sum += row[j];
    }

    // iv. Gather each process's row_sum back to Process 0
    MPI_Gather(
        &row_sum, // sendbuf: 1 int per process
        1,        // sendcount
        MPI_INT,  // sendtype
        all_sums, // recvbuf (significant only on root rank 0)
        1,        // recvcount: elements received from each process
        MPI_INT,  // recvtype
        0,        // root rank
        MPI_COMM_WORLD
    );

    // v. Process 0 prints the final array of row sums
    if (rank == 0) {
        printf("Row sums:");
        for (int i = 0; i < 4; i++) {
            printf(" %d", all_sums[i]);
        }
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}
