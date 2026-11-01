#include <stdio.h>
#include <omp.h>



void taskA() {
    int i; int sum = 0;
    for (i = 0; i < 1000; i++) sum += 1;
    printf("Task A computes %d\n", sum);
}


void taskB() {
    int i; int sum = 0;
    for (i = 0; i < 1000; i++) sum += 1;
    printf("Task B computes %d\n", sum);
}


int main() {
#pragma omp parallel sections num_threads(2)
{
    #pragma omp section
    { taskA(); }
    #pragma omp section
    { taskB(); }
}

}





