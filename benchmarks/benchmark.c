/*
 * C benchmark for comparison with Nova
 * Compile: cc -O2 -o benchmark_c benchmark.c
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
  printf("=== C Performance Benchmark ===\n");

  // Test 1: Sum of 1 to 1,000,000
  int64_t sum = 0;
  for (int i = 1; i <= 1000000; i++) {
    sum += i;
  }
  printf("Test 1: Sum 1 to 1,000,000 = %lld\n", (long long)sum);

  // Test 2: Count primes up to 10,000
  int count = 0;
  for (int n = 2; n <= 10000; n++) {
    bool is_prime = true;
    for (int d = 2; d * d <= n; d++) {
      if (n % d == 0) {
        is_prime = false;
        break;
      }
    }
    if (is_prime)
      count++;
  }
  printf("Test 2: Primes up to 10,000 = %d\n", count);

  // Test 3: Fibonacci(40)
  int64_t fib1 = 0, fib2 = 1;
  for (int i = 0; i < 40; i++) {
    int64_t next = fib1 + fib2;
    fib1 = fib2;
    fib2 = next;
  }
  printf("Test 3: Fibonacci(40) = %lld\n", (long long)fib1);

  return 0;
}
