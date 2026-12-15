#include <mpi.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    MPI_Init(&argc, &argv);

    
    int rank, size, val, result;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    printf("Hello from process %d of %d\n", rank, size);

    val = rank + 1;
    MPI_Allreduce(&val, &result, 1, MPI_INT, MPI_PROD,
                  MPI_COMM_WORLD);
    if (rank == 2)
        printf("Result = %d\n", result);
    MPI_Reduce(&val, &result, 1, MPI_INT, MPI_SUM, 0,
               MPI_COMM_WORLD);
    if (rank == 0)
        printf("Sum = %d\n", result);

    MPI_Finalize();

    return 0;
}
