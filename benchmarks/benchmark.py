#!/usr/bin/env python3
"""
Python benchmark for comparison with Nova
"""
import time

def main():
    print("=== Python Performance Benchmark ===")

    # Test 1: Sum of 1 to 1,000,000
    start = time.time()
    total = sum(range(1, 1000001))
    print(f"Test 1: Sum 1 to 1,000,000 = {total}")

    # Test 2: Count primes up to 10,000
    count = 0
    for n in range(2, 10001):
        is_prime = True
        d = 2
        while d * d <= n:
            if n % d == 0:
                is_prime = False
                break
            d += 1
        if is_prime:
            count += 1
    print(f"Test 2: Primes up to 10,000 = {count}")

    # Test 3: Fibonacci(40)
    fib1, fib2 = 0, 1
    for _ in range(40):
        fib1, fib2 = fib2, fib1 + fib2
    print(f"Test 3: Fibonacci(40) = {fib1}")

    elapsed = time.time() - start
    print(f"Total time: {elapsed:.3f}s")

if __name__ == "__main__":
    main()
