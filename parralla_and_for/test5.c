#include <stdio.h>
#include <omp.h>

int main()
{

    #pragma omp parallel num_threads(4)
    {
         #pragma omp for
        for (int i = 0; i < 8; i++){
            printf("First loop: Thread %d is processing iteration %d\n", omp_get_thread_num(), i);
        }




         #pragma omp for nowait
        for (int i = 0; i < 8; i++){
            printf("second loop: Thread %d is processing iteration %d\n", omp_get_thread_num(), i);
        }

        printf("Thread %d has finished its work\n", omp_get_thread_num());
    }


    return 0;
}