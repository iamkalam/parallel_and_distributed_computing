#include <stdio.h>
#include <omp.h>



int main() {
int sum = 0;
#pragma omp parallel num_threads(5)
{
    int i; int sum = 0;
    for (i = 0; i < 1000; i++) sum += 1;
    printf("Thread %d computes %d\n", omp_get_thread_num(), sum);
}
printf("Sum = %d\n", sum);
}
