#include <stdio.h>
#include <omp.h>

#define size 10 

int main() {

    int array[size] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int sum = 0;
    int max = 0;
    int min = 0;

    printf("The array is : ");
    for(int i = 0; i < size; i++) {    printf("The sum of the array is : %d\n", sum);

        printf("%d ", array[i]);
    }
    printf("\n");

    // Combined parallel and sections into one line for simplicity
    #pragma omp parallel sections num_threads(4)
    {
        // section for sum
        #pragma omp section
        {
            int local_sum = 0;
            for(int i = 0; i < size; i++) {
                local_sum += array[i];
            }
            sum = local_sum;
            printf("The sum of the array is : %d (Thread %d)\n", sum, omp_get_thread_num());
        } 

        // section for max
        #pragma omp section
        {
            int local_max = array[0];
            for(int i = 1; i < size; i++) { // Start at 1
                if(array[i] > local_max) {  // Compare with local_max!
                    local_max = array[i];
                }
            }
            max = local_max;
            printf("The max of the array is : %d (Thread %d)\n", max, omp_get_thread_num());
        }

        // section for min
        #pragma omp section
        {
            int local_min = array[0];
            for (int i = 1; i < size; i++) { // Start at 1
                if(array[i] < local_min) {   // Compare with local_min!
                    local_min = array[i];
                }
            }
            min = local_min;
            printf("The min of the array is : %d (Thread %d)\n", min, omp_get_thread_num());
        }
    } // Implicit barrier here: waits for all threads to finish

    // Print final results (Fixed typo: pringf -> printf)
    printf("The sum of the array is : %d\n", sum);
    printf("The max of the array is : %d\n", max);
    printf("The min of the array is : %d\n", min);

    return 0;
}