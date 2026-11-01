#include <stdio.h>
#include <omp.h>

int main(){

int x =1 ;
#pragma omp parallel num_threads(4)
{
    int local =x;
    local++;
    printf("HEllo from thread %d x =%d \n", omp_get_thread_num(),local);
}

printf("THe x is %d\n", x);


}