#include <cstdint>
#include <iostream>

template<typename T>
class Employee {
public:
    T getDerived(){ return static_cast<T&>(*this); }
    void printSalary(){ getDerived().printSalary(); }
};

class Engineer: public Employee<Engineer> {
public:
    void printSalary(){ std::cout << "Here is the salary"; }
};

template<typename T>
void printSalary(Employee<T> &e) {
    e.printSalary();
}

int32_t main() {
    Engineer engineer;
    printSalary(engineer);
}