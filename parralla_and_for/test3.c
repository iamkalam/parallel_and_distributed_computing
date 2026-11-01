#include <stdio.h>
#include <omp.h>

int main()
{
    int a[100], b[100], c[100];

    #pragma omp parallel num_threads(4)
    {
        #pragma omp for nowait
        for (int i = 0; i < 100; i++)
        {
            a[i] = i;
        }

        #pragma omp for
        for (int i = 0; i < 100; i++)
        {
            c[i] = 2*i;
        }

        #pragma omp for
        for (int i = 0; i < 100; i++)
        {
            b[i] = a[99 - i] - c[99 - i];
        }
    }

    printf("%d\n", b[25]);

    return 0;
}