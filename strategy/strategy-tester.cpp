#include "sma-crossover-strategy.h"
#include "strategy.h"

int32_t main() {

    const SMA_Crossover_Strategy strategy{"ohlc-loader/data.csv"};
    strategy.testStrategy();
}
