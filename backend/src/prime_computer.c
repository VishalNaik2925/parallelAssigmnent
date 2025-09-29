#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#include <string.h>
#include "prime_computer.h"

int is_prime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    int limit = (int)sqrt(n);
    for (int i = 5; i <= limit; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
    }
    return 1;
}

int is_prime_optimized(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    
    // More optimized version for very large numbers
    if (n < 25) return 1;
    
    int limit = (int)sqrt(n);
    for (int i = 5; i <= limit; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
    }
    return 1;
}

Result compute_primes_serial(int limit) {
    int count = 0;
    int* primes = malloc(limit * sizeof(int));
    int capacity = limit;
    
    double start = omp_get_wtime();
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            if (count < capacity) {
                primes[count] = i;
            }
            count++;
        }
    }
    double end = omp_get_wtime();
    
    Result res = {count, end - start, primes, capacity};
    return res;
}

Result compute_primes_parallel(int limit) {
    int count = 0;
    int* primes = malloc(limit * sizeof(int));
    int capacity = limit;
    
    double start = omp_get_wtime();
    #pragma omp parallel for reduction(+:count)
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            #pragma omp critical
            {
                if (count < capacity) {
                    primes[count] = i;
                }
            }
            count++;
        }
    }
    double end = omp_get_wtime();
    
    Result res = {count, end - start, primes, capacity};
    return res;
}

Result compute_primes_with_progress(int limit, int parallel, Progress* progress) {
    int count = 0;
    int* primes = malloc(limit * sizeof(int));
    int capacity = limit;
    
    double start = omp_get_wtime();
    
    if (parallel) {
        #pragma omp parallel for reduction(+:count)
        for (int i = 2; i <= limit; i++) {
            if (is_prime(i)) {
                #pragma omp critical
                {
                    if (count < capacity) {
                        primes[count] = i;
                    }
                }
                count++;
            }
            
            // Update progress (thread-safe)
            #pragma omp critical
            {
                if (progress) {
                    progress->current = i;
                    progress->total = limit;
                    progress->count = count;
                    progress->elapsed_time = omp_get_wtime() - start;
                }
            }
        }
    } else {
        for (int i = 2; i <= limit; i++) {
            if (is_prime(i)) {
                if (count < capacity) {
                    primes[count] = i;
                }
                count++;
            }
            
            // Update progress
            if (progress) {
                progress->current = i;
                progress->total = limit;
                progress->count = count;
                progress->elapsed_time = omp_get_wtime() - start;
            }
        }
    }
    
    double end = omp_get_wtime();
    Result res = {count, end - start, primes, capacity};
    return res;
}

void free_result(Result* result) {
    if (result && result->primes) {
        free(result->primes);
        result->primes = NULL;
        result->primes_capacity = 0;
    }
}

int get_prime_count_estimate(int limit) {
    // Prime Number Theorem approximation: π(n) ≈ n/ln(n)
    if (limit < 2) return 0;
    return (int)(limit / log(limit));
}

int* get_primes_up_to(int limit, int* count) {
    *count = 0;
    int* primes = malloc(get_prime_count_estimate(limit) * sizeof(int));
    
    for (int i = 2; i <= limit; i++) {
        if (is_prime(i)) {
            primes[(*count)++] = i;
        }
    }
    
    primes = realloc(primes, *count * sizeof(int));
    return primes;
}

double calculate_efficiency(double serial_time, double parallel_time, int threads) {
    if (parallel_time <= 0) return 0;
    return (serial_time / parallel_time) / threads * 100;
}

void run_benchmark_suite(int max_limit) {
    printf("Running Prime Computation Benchmark Suite\n");
    printf("========================================\n");
    
    int test_limits[] = {10000, 50000, 100000, 250000, 500000};
    int num_tests = sizeof(test_limits) / sizeof(test_limits[0]);
    
    for (int i = 0; i < num_tests && test_limits[i] <= max_limit; i++) {
        int limit = test_limits[i];
        printf("\nTesting with limit: %d\n", limit);
        
        // Serial test
        double start = omp_get_wtime();
        Result serial = compute_primes_serial(limit);
        double serial_time = omp_get_wtime() - start;
        
        // Parallel test
        start = omp_get_wtime();
        Result parallel = compute_primes_parallel(limit);
        double parallel_time = omp_get_wtime() - start;
        
        printf("  Serial:   %d primes in %.6f seconds\n", serial.count, serial.time);
        printf("  Parallel: %d primes in %.6f seconds\n", parallel.count, parallel.time);
        printf("  Speedup:  %.2fx faster\n", serial.time / parallel.time);
        printf("  Efficiency: %.1f%%\n", calculate_efficiency(serial.time, parallel.time, omp_get_max_threads()));
        
        free_result(&serial);
        free_result(&parallel);
    }
}

double get_cpu_usage() {
    // Simplified CPU usage estimation based on computation load
    return omp_get_wtime() * 100; // Placeholder implementation
}

int get_thread_count() {
    return omp_get_max_threads();
}
