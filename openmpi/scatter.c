#include <stdio.h>
#include <mpi.h>

int main(){
    
int rank , size ;
int sendbuf[8];
int recvbuf[2]; 

MPI_Init(NULL, NULL);

MPI_Comm_rank(MPI_COMM_WORLD, &rank);
MPI_Comm_size(MPI_COMM_WORLD, &size);

if (rank ==0){ 
    for (int i =0 ; i<8; i++){
        sendbuf[i] = i;
    }
}
MPI_Scatter(&sendbuf,2,MPI_INT, &recvbuf, 2 , MPI_INT, 0 , MPI_COMM_WORLD);


printf("Rank %d received data %d %d from rank 0\n", rank, recvbuf[0], recvbuf[1]);


MPI_Finalize();
return 0;
}