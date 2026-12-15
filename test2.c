#include <stdio.h>
#include <omp.h>
#include <unistd.h> 

int main (){
int a = 5;
#pragma omp parallel num_threads(3)
{
    #pragma omp atomic
    a += omp_get_thread_num(); // ALL threads are modifying the SAME variable 'a'

    #pragma omp barrier
   
    #pragma omp critical
    printf("T%d: a=%d\n", omp_get_thread_num(), a);
}
printf("Final: a=%d\n", a);


}