#include <stdio.h>
#include <omp.h>

int main (){

int n =10;
int pattial[4] = {1,1,1,1};

int result = 1;


#pragma omp parallel num_threads(4)
{
    int t_id = omp_get_thread_num();
    int local =1 ;


    #pragma omp for
    for (int i = 1; i <= n; i++){
        local *= i;
    }

    pattial[t_id] = local;
}

for (int i = 0; i<4; i++){
    result *= pattial[i];
}


printf("The factoral of n %d is %ld\n", n, result);

}