#include <stdio.h>
#include <omp.h>

int main(){


#pragma omp parrallel num_threads(2)
{

    #pragma omp sinlge 
    {
        #pragma omp taskgroup 
        {
            for (int i =0 ;i<10;i++){
                #pragma omp task 
                {
                    printf("Thread %d is executing iteration %d\n", omp_get_thread_num(), i);
                }

            }
        }
    printf("all the threads have completed their iterations\n");
    }



}







}