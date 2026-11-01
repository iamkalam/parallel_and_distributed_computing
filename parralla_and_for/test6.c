#include <stdio.h>
#include <omp.h>



//second notation of for we can do this asloo


int main()
{

#pragma omp parallel for 
        for (int i = 0; i < 8; i++)
        {
            printf("First loop: Thread %d is processing iteration %d\n", omp_get_thread_num(), i);
        }
    

#pragma omp parallel for
        for (int i = 0; i < 8; i++)
        {
            printf("second loop: Thread %d is processing iteration %d\n", omp_get_thread_num(), i);
        }
    
}