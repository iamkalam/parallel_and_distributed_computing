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

//reduce at the root i.e 0 

MPI_Reduce(&sendbuf, &recvbuf, 1 , MPI_INT, MPI_SUM, 0 ,MPI_COMM_WORLD);

if (rank ==0){
    
printf("The sum of all the values is %d",recvbuf);
}
printf("\n");

MPI_Finalize();

return 0;


}