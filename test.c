#include <stdio.h>
#include <omp.h>

int main() {
    int n = 10;
    int value = 5;

    #pragma omp parallel for shared(value) num_threads(2) /* CLAUSE */
    for (int i = 0; i < n; i++) {
        value = i * 3;
        printf("Thread %d: i = %d, value = %d\n", omp_get_thread_num(), i, value);
    }

    printf("Final value = %d\n", value);

    return 0;
}