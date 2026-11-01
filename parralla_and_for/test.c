/*#include <stdio.h>
#include <omp.h>

int main () {
 int x=5;
    // The opening brace MUST be on a new line
    #pragma omp parallel num_threads(4)
    {
        int i = omp_get_thread_num();
        x++;
        printf("hello from %d   %d \n", i  , x);
    }

    return 0;
} */

#include <stdio.h>
#include <omp.h>

int main()
{

    double D[10]; // Every value of D is 1

    for(int i=0; i<10; i++){
        D[i] = 1;
    }

#pragma omp parallel num_threads(4)
    {
        int i;
        double sum = 0;
        for (i = 0; i < 10; i++){
            sum += D[i];
        printf(" Thread %d computes %f \n ", omp_get_thread_num(), sum);
    }
    printf("Total sum is %f \n", sum);
}

}   