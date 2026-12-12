#include <stdio.h>
#include <mpi.h>


int main(){

MPI_Init(NULL, NULL);

int rank , size ;
MPI_Comm_rank(MPI_COMM_WORLD ,  &rank );
MPI_Comm_size(MPI_COMM_WORLD , &size );

int data[6] = {0, 1, 2, 3, 4, 5};  //full data on root 

int sendcount [3] = {2, 1, 3}; //number of elements to send to each process
int displs[3] = {0, 2, 3}; //displacements

int recvbuf[3]; //buffer to recive data large enough to hold the maximum number of elements that can be received

MPI_Scatterv(&data , sendcount , displs, MPI_INT,&recvbuf ,sendcount[rank], MPI_INT, 0 , MPI_COMM_WORLD);

//sendcount[rank] this give each rank its recv count as its sepofied in sendcount array according to its rank eg rank 0 will get 2 elements, rank 1 will get 1 element and rank 2 will get 3 elements

printf("Rank %d received data: ", rank);
for (int i = 0; i < sendcount[rank]; i++) {
    printf("%d ", recvbuf[i]);
}
printf("\n");
MPI_Finalize(); 



    return 0;
}