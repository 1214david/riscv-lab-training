#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 50000000

static double elapsed_sec(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) +
           (double)(end.tv_nsec - start.tv_nsec) * 1e-9;
}

long long sum_index(const int *arr, size_t n) {
    long long sum = 0;
    for (size_t i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum;
}

long long sum_pointer(const int *arr, size_t n) {
    long long sum = 0;
    const int *p = arr;
    const int *end = arr + n;
    while (p < end) {
        sum += *p;
        p++;
    }
    return sum;
}

int main(void) {
    int *arr = (int *)malloc(sizeof(int) * N);
    if (!arr) {
        perror("malloc failed");
        return 1;
    }

    srand(42);
    for (size_t i = 0; i < N; i++) {
        arr[i] = rand() % 100;
    }

    struct timespec t0, t1;

    clock_gettime(CLOCK_MONOTONIC, &t0);
    long long s_idx = sum_index(arr, N);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double dt_idx = elapsed_sec(t0, t1);

    clock_gettime(CLOCK_MONOTONIC, &t0);
    long long s_ptr = sum_pointer(arr, N);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double dt_ptr = elapsed_sec(t0, t1);

    printf("index sum:   %lld, time: %.6f s\n", s_idx, dt_idx);
    printf("pointer sum: %lld, time: %.6f s\n", s_ptr, dt_ptr);

    free(arr);
    return 0;
}
