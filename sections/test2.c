#include <stdio.h>
#include <omp.h>


int main(){

#pragma omp parallel num_threads(2) 
{
    #pragma omp sections nowait
    {
        #pragma omp section 
        {
            printf("Thread %d is executing section 1\n", omp_get_thread_num());
        }

        #pragma omp section
        {
            printf("Thread %d is executing section 2\n", omp_get_thread_num());
        }


    }
    printf("ALL threads have completed their sections\n");

}


}