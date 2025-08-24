//
// Created by dj on 8/21/25.
//
#pragma once
#include <array>
#include <cmath>
#include <fstream>
#include <iosfwd>
#include <iostream>
#include <sstream>

namespace OHLC {


class Candle {
private:
    float_t open;
    float_t high;
    float_t low;
    float_t close;
    int32_t volume;
    int64_t timestamp;
public:
    Candle(const float_t open, const float_t high, const float_t low, const float_t close, const int32_t volume,
           const int64_t timestamp)
        : open(open),
          high(high),
          low(low),
          close(close),
          volume(volume),
          timestamp(timestamp) {
    }

    Candle()=default;

    [[nodiscard]] float_t get_open() const { return open; }

    [[nodiscard]] float_t get_high() const { return high; }

    [[nodiscard]] float_t get_low() const { return low; }

    [[nodiscard]] float_t get_close() const { return close; }

    [[nodiscard]] int32_t get_volume() const { return volume; }

    [[nodiscard]] int64_t get_timestamp() const { return timestamp; }
};

template <int32_t N = 375>
class DataLoader {
    std::fstream file;
    std::array<Candle, N> candles={};

public:
    explicit DataLoader(const std::string& filePath) {
        file = std::fstream();
        file.open(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file");
        }
    };
    void parseData() {
        int c=0;
        std::string line;
        getline(file, line);
        while (std::getline(file, line)) {
            std::string field;
            std::stringstream ss(line);
            std::getline(ss, field, ',');
            const float_t open = std::stof(field);
            std::getline(ss, field, ',');
            const float_t high = std::stof(field);
            std::getline(ss, field, ',');
            const float_t low = std::stof(field);
            std::getline(ss, field, ',');
            const float_t close = std::stof(field);
            std::getline(ss, field, ',');
            const int32_t volume = std::stoi(field);
            std::getline(ss, field, ',');
            const int64_t timestamp = std::stoll(field);

            this->candles[c++]=Candle{open,high,low,close,volume,timestamp};
        }
    }

 const std::array<Candle, N> & getCandles() const {
        return candles;
    }
};

}
