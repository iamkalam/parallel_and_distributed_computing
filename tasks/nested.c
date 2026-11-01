#include <stdio.h>
#include <omp.h>        


int main(){
    #pragma omp parallel num_threads(4)
    {
        #pragma omp single
        {
            printf("The paraent task is executed by thread %d\n", omp_get_thread_num());


            #pragma omp task
            {
                printf("The child task is executed by thread %d\n", omp_get_thread_num());
            }

            printf("The parent task is finished\n");




}

}

}