#include <stdio.h>
#include <omp.h>
#include <unistd.h> 

int main() {
    // int n = 10;
    // int value = 5;

    // #pragma omp parallel for shared(value) num_threads(2) /* CLAUSE */
    // for (int i = 0; i < n; i++) {
    //     value = i * 3;
    //     printf("Thread %d: i = %d, value = %d\n", omp_get_thread_num(), i, value);
    // }

    // printf("Final value = %d\n", value);




    // int x = 0;
    
    // #pragma omp parallel num_threads(4)
    // {
    //     int tid = omp_get_thread_num();
        
    //     // --- BLOCK A ---
    //     #pragma omp single nowait
    //     { 
    //         x = 1; 
    //         usleep(10000); // Force a delay so 'B' can print first
    //         printf("A:%d (Thread %d) at time %f\n", x, tid, omp_get_wtime()); 
    //     }
        
    //     // --- BLOCK B ---
    //     #pragma omp single nowait
    //     { 
    //         x = 2; 
    //         printf("B:%d (Thread %d) at time %f\n", x, tid, omp_get_wtime()); 
    //     }
        
    //     // --- THE BARRIER ---
    //     #pragma omp barrier
        
    //     // --- MASTER PRINT ---
    //     #pragma omp master
    //     { 
    //         printf("C:%d (Thread %d) at time %f\n", x, tid, omp_get_wtime()); 
    //     }
    // }
    // return 0;



    int count = 0;
#pragma omp parallel num_threads(8)
{
#pragma omp atomic
count++;
#pragma omp for nowait
for (int i = 0; i < 16; i++) {
#pragma omp atomic
count++;
}
}
printf("%d\n", count);


int a = 5;
#pragma omp parallel firstprivate(a) num_threads(3)
{
a += omp_get_thread_num();
#pragma omp critical
printf("T%d: a=%d\n", omp_get_thread_num(), a);
}
printf("Final: a=%d\n", a);
}
