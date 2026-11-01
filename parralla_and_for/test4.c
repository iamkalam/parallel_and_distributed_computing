#include <stdio.h>
#include <omp.h>

int main() {
    int n = 1000;
    int arr[n];
    
    // i. Create an array of 1,000 integers initialized with values from 1 to 1000.
    for (int i = 0; i < n; i++) {
        arr[i] = i + 1; 
    }
    
    // Initialize sum to 0
    long long sum = 0; // Using long long just to be safe, though int is fine here

    // ii. Compute the sum of all elements in the array in parallel.
    // iii. Use appropriate technique to avoid race conditions (reduction clause).
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    // iv. Print the final sum from the main thread only.
    // Since the parallel region has ended, we are back in the main thread here.
    printf("The final sum is: %lld\n", sum);

    return 0;
}