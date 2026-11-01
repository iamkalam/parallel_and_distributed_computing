//removuing the impilct barrir 


#include <stdio.h>
#include <omp.h>

int main()
{
 #pragma omp parallel num_threads(4)
    {

    #pragma omp for nowait  
        for (int i = 0; i < 4; i++)
        {
            printf(" loop 1Thread %d is executing iteration %d\n", omp_get_thread_num(), i);
        }
      #pragma omp for 
        for (int i = 4; i <10 ; i++)
        {
            printf(" loop 2Thread %d is executing iteration %d\n", omp_get_thread_num(), i);
        }



    if(omp_get_thread_num() == 0) {
    printf("all the threads have completed their iterations\n");
    }
    
    
    
    }


  

}

  

