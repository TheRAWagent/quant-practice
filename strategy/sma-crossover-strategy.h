#ifndef C_SMA_CROSSOVER_STRATEGY_H
#define C_SMA_CROSSOVER_STRATEGY_H
#include <algorithm>

#include "strategy.h"

class SMA_Crossover_Strategy : public Strategy<SMA_Crossover_Strategy> {
public:
    explicit SMA_Crossover_Strategy(const std::string &filePath) : Strategy<SMA_Crossover_Strategy>(filePath) {
    }

    void testStrategy() const {
        constexpr int8_t SMA_SMALL_SIZE = 20, SMA_LARGE_SIZE = 50;
        int32_t sma1Start = 0, sma1End = 0, sma2Start = 0, sma2End = 0;
        float_t sma1Sum = 0, sma2Sum = 0;
        std::for_each(std::begin(this->dataLoader.getCandles()), std::end(this->dataLoader.getCandles()),
                      [&sma1Start, &sma1End, &sma2End, &sma2Start, &sma1Sum, &sma2Sum, this](const OHLC::Candle &c) {
                          const float_t sma1InitialValue = sma1Sum / SMA_SMALL_SIZE;
                          const float_t sma2InitialValue = sma2Sum / SMA_LARGE_SIZE;
                          sma1Sum += c.get_close();
                          sma2Sum += c.get_close();
                          sma1Start++;
                          sma2Start++;
                          if (sma1Start - sma1End >= SMA_SMALL_SIZE) {
                              sma1Sum -= this->dataLoader.getCandles()[sma1End].get_close();
                              sma1End++;
                          }
                          if (sma2Start - sma2End >= SMA_LARGE_SIZE) {
                              sma2Sum -= this->dataLoader.getCandles()[sma2End].get_close();
                              sma2End++;
                          }
                          const float_t sma1Value = sma1Sum / SMA_SMALL_SIZE;
                          const float_t sma2Value = sma2Sum / SMA_LARGE_SIZE;

                          if (sma1End - sma1Start + 1 == SMA_SMALL_SIZE && sma2End - sma2Start + 1 == SMA_LARGE_SIZE) {
                              if (sma1InitialValue > sma2InitialValue && sma1Value < sma2Value) {
                                  std::cout << "Sell: " << c.get_close() << "\n";
                              } else if (sma1InitialValue < sma2InitialValue && sma1Value > sma2Value) {
                                  std::cout << "Buy: " << c.get_close() << "\n";
                              }
                          }
                      });
    }
};

#endif //C_SMA_CROSSOVER_STRATEGY_H
