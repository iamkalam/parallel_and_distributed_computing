#include <stdio.h>
#include <omp.h>

int main() {
    int i;
    int arr[4] = {1, 2, 3, 4};       // Sample data for arithmetic
    int bits[4] = {6, 5, 3, 7};      // Binary: 0110, 0101, 0011, 0111
    int flags[4] = {1, 1, 0, 1};     // Boolean flags (1 = true, 0 = false)

    // 1. Addition (+) | Identity = 0
    int sum = 0;
    #pragma omp parallel for reduction(+:sum)
    for (i = 0; i < 4; i++) {
        sum += arr[i]; // 0 + (1 + 2 + 3 + 4) = 10
    }

    // 2. Multiplication (*) | Identity = 1
    int prod = 1;
    #pragma omp parallel for reduction(*:prod)
    for (i = 0; i < 4; i++) {
        prod *= arr[i]; // 1 * (1 * 2 * 3 * 4) = 24
    }

    // 3. Subtraction (-) | Identity = 0
    // Note: Private copies subtract values, then OpenMP ADDS all private copies to 'diff'
    int diff = 100;
    #pragma omp parallel for reduction(-:diff)
    for (i = 0; i < 4; i++) {
        diff -= arr[i]; // 100 + (-1 - 2 - 3 - 4) = 90
    }

    // 4. Bitwise AND (&) | Identity = ~0 (All 1s in binary)
    int bit_and = ~0;
    #pragma omp parallel for reduction(&:bit_and)
    for (i = 0; i < 4; i++) {
        bit_and &= bits[i]; // 0110 & 0101 & 0011 & 0111 = 0000 (0)
    }

    // 5. Bitwise OR (|) | Identity = 0
    int bit_or = 0;
    #pragma omp parallel for reduction(|:bit_or)
    for (i = 0; i < 4; i++) {
        bit_or |= bits[i]; // 0110 | 0101 | 0011 | 0111 = 0111 (7)
    }

    // 6. Bitwise XOR (^) | Identity = 0
    int bit_xor = 0;
    #pragma omp parallel for reduction(^:bit_xor)
    for (i = 0; i < 4; i++) {
        bit_xor ^= bits[i]; // 0110 ^ 0101 ^ 0011 ^ 0111 = 0111 (7)
    }

    // 7. Logical AND (&&) | Identity = 1 (true)
    int all_true = 1;
    #pragma omp parallel for reduction(&&:all_true)
    for (i = 0; i < 4; i++) {
        all_true = all_true && flags[i]; // 1 && 1 && 0 && 1 = 0 (false)
    }

    // 8. Logical OR (||) | Identity = 0 (false)
    int any_true = 0;
    #pragma omp parallel for reduction(||:any_true)
    for (i = 0; i < 4; i++) {
        any_true = any_true || flags[i]; // 1 || 1 || 0 || 1 = 1 (true)
    }

    printf("1. Addition (+)    : %d\n", sum);
    printf("2. Multiply (*)    : %d\n", prod);
    printf("3. Subtract (-)    : %d\n", diff);
    printf("4. Bitwise AND (&) : %d\n", bit_and);
    printf("5. Bitwise OR (|)  : %d\n", bit_or);
    printf("6. Bitwise XOR (^): %d\n", bit_xor);
    printf("7. Logical AND (&&): %d\n", all_true);
    printf("8. Logical OR (||) : %d\n", any_true);

    return 0;
}
