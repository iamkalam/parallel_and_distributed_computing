#include <stdio.h>
#include <omp.h>

int main() {
    int imax = 10;
    int ifirst = 10;
    int i, i2;
    int j[11]; // Size 11 to safely hold indices 1 through 10

    // Set 4 threads to make the collision easier to spot
    omp_set_num_threads(4);

    #pragma omp parallel for private(i2)
    for (i = 1; i <= imax; i++) {
        int tid = omp_get_thread_num();
        
        i2 = 2 * i;
        
        // Print immediately after writing to shared 'i2'
        printf("Thread %d | i = %2d | assigned i2 = %2d (expected %2d)\n", 
               tid, i, i2, 2 * i);
               
        j[i] = ifirst + i2;
    }

    printf("\n--- Final Array Results ---\n");
    for (i = 1; i <= imax; i++) {
        int expected = ifirst + (2 * i);
        printf("j[%2d] = %2d (expected %2d) %s\n", 
               i, j[i], expected, (j[i] != expected ? "<-- DATA RACE!" : ""));
    }
printf("ifirst = %d\n", ifirst);
    return 0;
}
