#include <stdio.h>
#include <omp.h>


//reursive function to calculate the nth fibonacci number
int fib(int n){
    if(n<=1){
        return n;
    }

    int x , y;

    //spwan a task for calculating the left brnch n-1
    #pragma omp task shared(x)
    {
        x = fib(n-1);
    }

      //spwan a task for calculating the right brnch n-2
    #pragma omp task shared(y)
    {
        y = fib(n-2);
    }

    //wait for the tasks to complete
    #pragma omp taskwait    

    return x+y;

}



int main (){
int n =10;
int result = 1;

#pragma omp parallel num_threads(4)
{
    #pragma omp single nowait
    {
        result =fib(n);
    }
}


printf("The fibonacci of n %d is = %d\n", n, result);


    return 0;
}