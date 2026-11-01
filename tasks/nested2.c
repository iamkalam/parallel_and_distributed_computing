#include <stdio.h>
#include <omp.h>        


int main(){
    #pragma omp parallel num_threads(4)
    {
        #pragma omp single nowait
        {


            #pragma omp task 
            {
                printf("A");
                #pragma omp task
                {
                    printf("B");
                    #pragma omp task 
                    {
                        printf("C");
                    }
                }
            }


}

printf("test");

}

}