#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>


int main(){

int rank , size ;

MPI_Init(NULL, NULL);


MPI_Comm_rank(MPI_COMM_WORLD, &rank);
MPI_Comm_size(MPI_COMM_WORLD, &size);   

int sendbuf=(rank + 1) *10; // each process will send its rank + 1
int *rcvbuf = malloc(size * sizeof(int)); // allocate memory for receiving buffer

MPI_Allgather(&sendbuf, 1 , MPI_INT, rcvbuf, 1 , MPI_INT, MPI_COMM_WORLD);

printf("Rank %d send data: %d\n recieved", rank, sendbuf);
for(int i = 0; i < size; i++) {
    printf("%d ", rcvbuf[i]);
}
printf("\n");
MPI_Finalize();     

return 0;

}