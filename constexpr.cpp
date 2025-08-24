//
// Created by dj on 8/16/25.
//

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <vector>

template<typename T, std::size_t N, std::size_t M>
constexpr std::array<T, M - N + 1> calculateMovingAverage(const std::array<T, M>& values) {
    std::array<T, M - N + 1> result{};
    T avg = 0;
    for (std::size_t i = 0; i < N; ++i) {
        avg += values[i];
    }
    result[0] = avg / N;
    for (std::size_t i = N; i < M; ++i) {
        avg = avg + values[i] - values[i - N];
        result[i - N + 1] = avg / N;
    }
    return result;
}

int32_t main() {
    constexpr std::array<int32_t, 20> values = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20};
    constexpr std::array<int32_t, 16> movingAverage = calculateMovingAverage<int32_t, 5, 20>(values);

    std::for_each(std::begin(movingAverage),end(movingAverage),[](const int32_t value) {
        std::cout << value << std::endl;
    });
}