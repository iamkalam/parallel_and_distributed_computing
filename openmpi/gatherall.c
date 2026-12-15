#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>


int main(){

int rank , size ;

MPI_Init(NULL, NULL);


MPI_Comm_rank(MPI_COMM_WORLD, &rank);
MPI_Comm_size(MPI_COMM_WORLD, &size);   

int sendbuf[2]={ rank , rank*10 }; // each process will send its rank + 1
int *rcvbuf = malloc(2 *size * sizeof(int)); // allocate memory for receiving buffer

MPI_Allgather(sendbuf, 2 , MPI_INT, rcvbuf, 2 , MPI_INT, MPI_COMM_WORLD);

printf("Rank %d send data: %d %d\n recieved", rank, sendbuf[0], sendbuf[1]);
for(int i = 0; i < 2* size; i++) {
    printf("%d ", rcvbuf[i]);
}
printf("\n\n");
MPI_Finalize();         

return 0;

}