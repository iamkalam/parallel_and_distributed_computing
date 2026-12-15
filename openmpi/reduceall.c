#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>


int main (){


int rank , size , sendbuf , recvbuf;

MPI_Init(NULL, NULL);

MPI_Comm_rank(MPI_COMM_WORLD, &rank);
MPI_Comm_size(MPI_COMM_WORLD, &size);   

// each process will send its rank + 1
sendbuf = rank + 1;


    

//Allreduce all the processes, all processes will have the sum of all the values
MPI_Allreduce(&sendbuf, &recvbuf, 1 , MPI_INT, MPI_SUM, MPI_COMM_WORLD);
    printf("Rank %d received sum: %d\n", rank, recvbuf);

printf("\n");

MPI_Finalize();

return 0;


}