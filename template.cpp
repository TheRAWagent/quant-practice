#include <array>
#include<cstdint>
#include<iostream>

class point {
public:
    std::uint8_t x;
    std::uint8_t y;

    // point(const std::uint8_t x, const std::uint8_t y): x(x),y(y){}
    point(std::uint8_t x, std::uint8_t y)
        : x(x),
          y(y) {
    }

    std::uint16_t squared_euclidean_distance() const {
        const std::uint16_t x2(std::uint16_t(x) * (x));
        const std::uint16_t y2(std::uint16_t(y) * (y));
        return x2 + y2;
    }
};

template<typename T>
T add(const T &a, const T &b) {
    return a + b;
}

int32_t main() {
    constexpr int32_t a = 10;
    constexpr int32_t b = 20;
    std::cout << add(a, b) << std::endl;
    constexpr std::array<std::uint8_t, 3U> login_key
{
    {
        UINT8_C(0x01),
        UINT8_C(0x02),
        UINT8_C(0x03)
}
};
    auto as = alignof(short);
    auto ai = alignof(int);
    auto al = alignof(long);
    auto all = alignof(long long);
    std::cout << as << " " << ai << " " << al << " " << all << std::endl;
    // Could be 2, 4,...
    // Could be 2, 4,...
    // Could be 4, 8,...
    // Could be 8,...
    // point p1;
    // point p2{UINT8_C(31),UINT8_C(47)};

    // std::uint16_t d1 = p1.squared_euclidean_distance();

    // std::uint16_t d2 = p2.squared_euclidean_distance();

    // std::cout << " " << d2;
}
