//
// Created by dj on 8/18/25.
//

#include <cstdint>
#include <fstream>
#include <iosfwd>
#include <iostream>

class RAII {
public:
    std::fstream file;

    RAII() {
        file = std::fstream();
        file.open("analytics.py");
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file");
        }
        std::string line;
        while (std::getline(file, line)) {
            std::cout << line << std::endl;
        }
        file.clear();
        file.seekg(0);
    }

    ~ RAII() {
        file.close();
        std::cout << "File closed" << std::endl;
    }
};

int32_t main() {
    RAII raii;
}
