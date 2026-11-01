#include <stdio.h>
#include <omp.h>


void task(){
    printf("Thread %d is executing the task\n", omp_get_thread_num());

}
int main()

{


#pragma omp parallel num_threads(4)
  {

    #pragma omp single 
    {
        #pragma omp task
        {
        
            printf("The paraent task is executed by thread %d\n", omp_get_thread_num());


            #pragma omp task
            {
                printf("The child task is executed by thread %d\n", omp_get_thread_num());
            }

            printf("The prrent is ended by thread %d\n", omp_get_thread_num());
        }


    }   // implict barrier of single directive


    printf("outsie the single   \n");


}

}




   