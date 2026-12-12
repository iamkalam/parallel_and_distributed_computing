#include <stdio.h>
#include <mpi.h>

int main()
{

    MPI_Init(NULL, NULL);

    MPI_Request request;
    MPI_Status status;
    int flag;
    int buffer[4] = {1, 2, 3, 4};
    int sum;

    int rank;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0)
    {
        MPI_Isend(buffer, 4, MPI_INT, 1, 1, MPI_COMM_WORLD, &request);

        printf("Sending data to rank 1\n");

        MPI_Wait(&request, &status);

        printf("Sent: %d\n", buffer[0]);
    }
    else if (rank == 1)
    {
        MPI_Irecv(buffer, 4, MPI_INT, 0, 1, MPI_COMM_WORLD, &request);

        printf("Waiting for data from rank 0\n");

        MPI_Test(&request, &flag, &status);
        printf("Flag: %d\n", flag);
        if (flag == 0)
        {
            MPI_Wait(&request, &status);
        }
        printf("Received: %d\n", buffer[0]);
    }
        MPI_Finalize();

    return 0;
}