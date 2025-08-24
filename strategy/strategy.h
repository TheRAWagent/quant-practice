#ifndef C_STRATEGY_H
#define C_STRATEGY_H

#include "../ohlc-loader/ohlc-loader-exec.h"

    template<typename T>
    class Strategy {
    protected:
        OHLC::DataLoader<> dataLoader;
    public:
        T getDerived(){ return static_cast<T&>(*this); }
        void testStrategy(){ getDerived().testStrategy(); }

        explicit Strategy(const std::string& filePath): dataLoader(filePath) {
            this->dataLoader.parseData();
        }

    };


#endif //C_STRATEGY_H