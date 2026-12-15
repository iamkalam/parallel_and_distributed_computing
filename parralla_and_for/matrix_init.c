#include <stdio.h>
#include <omp.h>

int main (){

int Matrix[4][6];

#pragma omp parallel for num_threads(4)
for (int i=0; i<4 ;i++){
    for (int j=0;j<6;j++){
        Matrix[i][j] = i*j;
    }

printf("Thread %d is executing row %d\n", omp_get_thread_num(), i);

}


for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 6; j++) {
            printf("%d ", Matrix[i][j]);
        }
        printf("\n");
    }



 

}