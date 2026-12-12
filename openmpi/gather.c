#include <stdio.h>
#include <mpi.h>


int main(){
    
MPI_Init(NULL, NULL);


int rank , size ;
int sendbuf;
int revbuf[4];
MPI_Comm_rank(MPI_COMM_WORLD, &rank);
MPI_Comm_size(MPI_COMM_WORLD, &size);   


sendbuf = (rank + 1) *10; // each process will send its rank + 1
MPI_Gather(
    &sendbuf, 1 , MPI_INT, // send 1 integer from each process
    &revbuf, 1 , MPI_INT, // receive 1 integer from each process
    0 , MPI_COMM_WORLD // root process is 0
);


if (rank == 0) {
    printf("Rank %d received data: ", rank);
    for (int i = 0; i < size; i++) {
    printf("%d ", revbuf[i]);    
}
printf("\n");
}


MPI_Finalize();
return 0;
}