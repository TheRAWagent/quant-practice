#include <cstdint>
#include <iostream>
#include <optional>
#include <ostream>

template<typename T, const uint8_t N>
class RingBuffer {
    public:
    T data[N];
    uint8_t head;
    uint8_t tail;
    RingBuffer() {
        head = 0;
        tail = 0;
    }
    bool isEmpty() const {
        return head == tail;
    }
    bool isFull() const {
        return (head+1)%N==tail;
    }
    bool push(T item) {
        if (isFull())return false;
        data[head] = item;
        head = (head+1)%N;
        return true;
    }
    std::optional<T> pop() {
        if (isEmpty())return std::nullopt;
        T item = data[tail];
        tail = (tail+1)%N;
        return item;
    }
};

int32_t main() {
    RingBuffer<int32_t, 10> rb;
    rb.push(1);
    rb.push(2);
    rb.push(3);
    rb.push(4);
    rb.push(5);
    rb.push(6);
    rb.push(7);
    rb.push(8);
    rb.push(9);
    rb.push(10);
    std::cout << rb.isFull() << std::endl;
    std::cout << rb.isEmpty() << std::endl;
}
