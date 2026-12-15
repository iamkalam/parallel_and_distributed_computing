#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>


int main(){

int rank , size ;
MPI_Init(NULL, NULL);

MPI_Comm_rank(MPI_COMM_WORLD, &rank);
MPI_Comm_size(MPI_COMM_WORLD, &size);

//let each rank send its rank and rank*10 to all other ranks
int sendcount = rank+1 ;
int *localdata = malloc(sendcount * sizeof(int));

for(int i = 0; i < sendcount; i++){
    localdata[i] = rank;

}

int *global_data = NULL;
int revcount[3]={1,2,3}; // each rank will send 1,2,3 elements respectively
int displs[3]={0,1,3}; // displacements for each rank's data in the global array


if(rank==0){
    global_data = malloc((revcount[0]+revcount[1]+revcount[2]) * sizeof(int));

}
MPI_Gatherv(localdata,sendcount, MPI_INT, //   the local data to be sent from each rank
     global_data, revcount, displs, MPI_INT,  //the global data to be received at root rank, the counts and displacements for each rank's data
     0, MPI_COMM_WORLD);
  
     //  local sum, properly initialized
    int local_sum = 0;
    for (int i = 0; i < sendcount; i++)
        local_sum += localdata[i];



 if (rank == 0) {                               // ✅ only root prints
        int total = revcount[0] + revcount[1] + revcount[2];
        printf("Root received:");
        for (int i = 0; i < total; i++)
            printf(" %d", global_data[i]);
        printf("\n");
        free(global_data);
    } else {
        printf("Rank %d sent %d elements\n", rank, sendcount);
        printf("Rank %d local sum: %d\n", rank, local_sum);  
    }

    MPI_Finalize();

return 0;
}


