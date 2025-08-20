#include <stdio.h>
#include <stdlib.h>    // <-- Add this for malloc and free
#include <time.h>
#include <omp.h>

int main() {
    int size = 100;  // 100 million elements
    int *arr = malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Initialize the array
    for (int i = 0; i < size; i++) {
        arr[i] = i;
    }

    clock_t start = clock();

    long long sum = 0;

    // Parallel sum using OpenMP
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }

    clock_t end = clock();

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Sum = %lld\n", sum);
    printf("Execution time with parallel computing: %.6f seconds\n", time_spent);

    free(arr);
    return 0;
}
