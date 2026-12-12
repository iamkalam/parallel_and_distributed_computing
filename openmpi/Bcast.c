#include <stdio.h>
#include <mpi.h>


int main (){
 int data;
 int rank;

MPI_Init(NULL, NULL);
MPI_Comm_rank(MPI_COMM_WORLD, &rank);

if (rank ==0){
    data =100;
}

//broadcast the data from rank 0 to all other ranks
MPI_Bcast(&data, 1 , MPI_INT, 0 , MPI_COMM_WORLD);

if (rank != 0){
    printf("Rank %d received data %d from rank 0\n", rank, data);

}


MPI_Finalize();

}