#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE (16 * 1024 * 1024) // 16MB

int main() {
    char *A = (char *)malloc(ARRAY_SIZE);
    if (!A) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (size_t i = 0; i < ARRAY_SIZE; i++) {
        A[i] = 1;
    }

    printf("stride,avg_time(ns)\n");

    for (int stride = 1; stride <= 65536; stride *= 2) {
        volatile int sum = 0;
        int total_access = 10000000;

        clock_t start = clock();

        for (int i = 0; i < total_access; i++) {
            size_t index = ((size_t)i * stride) % ARRAY_SIZE;
            sum += A[index];
        }

        clock_t end = clock();

        double total_time = (double)(end - start) / CLOCKS_PER_SEC;
        double avg_time = (total_time / total_access) * 1e9;

        printf("%d,%.4f\n", stride, avg_time);
    }

    free(A);
    return 0;
}