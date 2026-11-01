#include <stdio.h>
#include <omp.h>

/*int main(){

int x =1 ;
#pragma omp parallel num_threads(4)
{
    int id = omp_get_thread_num();
    printf("HEllo from thread %d\n", id);
    x++;
    printf("x = %d\n", x);
}

printf("THe x is %d\n", x);


}
*/

int main(){

    int d[10];
    for (int i=0;i<10;i++){
        d[i]=1;
    }

    #pragma omp parallel num_threads(4)
{
int i;double sum = 0;
for (i=0;i<10;i++){
    sum += d[i];
    printf(" Thread %d computes %f \n ", omp_get_thread_num(), sum); 

}
printf("Total sum is %f \n", sum);

}
}