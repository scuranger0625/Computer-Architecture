#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ARRAY_SIZE (16 * 1024 * 1024) // 16MB
#define STRIDE 4096                       // 4KB = page size

int main() {
    char *A = (char *)malloc(MAX_ARRAY_SIZE);
    if (!A) {
        printf("Memory allocation failed\n");
        return 1;
    }

    // 初始化，避免 lazy allocation
    for (size_t i = 0; i < MAX_ARRAY_SIZE; i++) {
        A[i] = 1;
    }

    printf("array_size,avg_time(ns)\n");

    for (size_t array_size = 4096; array_size <= MAX_ARRAY_SIZE; array_size *= 2) {
        volatile int sum = 0;
        int total_access = 10000000;

        clock_t start = clock();

        for (int i = 0; i < total_access; i++) {
            size_t index = ((size_t)i * STRIDE) % array_size;
            sum += A[index];
        }

        clock_t end = clock();

        double total_time = (double)(end - start) / CLOCKS_PER_SEC;
        double avg_time = (total_time / total_access) * 1e9; // ns/access

        printf("%zu,%.4f\n", array_size, avg_time);
    }

    free(A);
    return 0;
}