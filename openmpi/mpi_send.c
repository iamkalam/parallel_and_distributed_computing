
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int myRank;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &myRank);

    if (myRank == 0)
    {
        int buffer = 3;

        MPI_Send(&buffer, 1, MPI_INT,
                 1, 123, MPI_COMM_WORLD);
        printf("the value %d has been sent to rank 1 \n", buffer);
    }
    else if (myRank == 1)
    {
        int buffer;

        MPI_Recv(&buffer, 1, MPI_INT,
                 0, 123, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);

        printf("Received: %d\n", buffer);
    }

    MPI_Finalize();

    return 0;
}
