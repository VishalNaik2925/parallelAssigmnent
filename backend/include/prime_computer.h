#ifndef PRIME_COMPUTER_H
#define PRIME_COMPUTER_H

typedef struct {
    int count;
    double time;
    int* primes;        // Array of found primes
    int primes_capacity; // Capacity of primes array
} Result;

typedef struct {
    int current;
    int total;
    int count;
    double elapsed_time;
} Progress;

// Core functions
int is_prime(int n);
int is_prime_optimized(int n);

// Computation functions
Result compute_primes_serial(int limit);
Result compute_primes_parallel(int limit);
Result compute_primes_with_progress(int limit, int parallel, Progress* progress);

// Utility functions
void free_result(Result* result);
int get_prime_count_estimate(int limit);
int* get_primes_up_to(int limit, int* count);
double calculate_efficiency(double serial_time, double parallel_time, int threads);

// Benchmark functions
void run_benchmark_suite(int max_limit);
double get_cpu_usage();
int get_thread_count();

#endif
