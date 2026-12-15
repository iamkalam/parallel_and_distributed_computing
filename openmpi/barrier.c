#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <unistd.h>


int main (){


int rank ;

MPI_Init(NULL, NULL);

MPI_Comm_rank(MPI_COMM_WORLD, &rank);

printf("Process before the barrier: %d\n", rank);
sleep(rank); // sleep for a random time to simulate work being done before the barrier

MPI_Barrier(MPI_COMM_WORLD);
printf("Process after the barrier: %d\n", rank);    
MPI_Finalize();

return 0;


}