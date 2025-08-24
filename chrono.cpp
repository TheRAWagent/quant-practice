
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <vector>
//
// Created by dj on 8/18/25.
//

int countPrimeNumbers(int n) {
    std::vector isPrime(n + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int32_t i = 2; i * i <= n; i++) {
        if (isPrime[i]) {
            for (int32_t j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }
    return std::count(std::begin(isPrime), std::end(isPrime), true);
}

template <int32_t N>
constexpr std::array<bool, N> getPrimes() {
    std::array<bool, N> isPrime{};
    isPrime[0] = isPrime[1] = true;
    for (int32_t i = 2; i * i < N; i++) {
        if (!isPrime[i]) {
            for (int32_t j = i * i; j < N; j += i) {
                isPrime[j] = true;
            }
        }
    }
    return isPrime;
}

template <int32_t N>
int countPrimesFast(int32_t n,const std::array<bool, N>& primes) {
    return std::count(std::begin(primes), std::begin(primes) + n + 1, false);
}

int32_t main() {
    const std::array<int32_t, 4> arr = {100, 1000, 10000, 100000};
    constexpr auto  primes = getPrimes<100001>();
    for (int i = 0; i < 4; i++) {
        auto start = std::chrono::high_resolution_clock::now();
        std::cout << countPrimeNumbers(arr[i]) << "\n";
        auto end = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        std::cout << elapsed.count() << "ns\n";
    }
    std::cout << "Now fast calculation" << "\n";
    for (int i = 0; i < 4; i++) {
        auto start = std::chrono::high_resolution_clock::now();
        std::cout << countPrimesFast<100001>(arr[i], primes) << "\n";
        auto end = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        std::cout << elapsed.count() << "ns\n";
    }
}
