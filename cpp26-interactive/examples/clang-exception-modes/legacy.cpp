#include "port.hpp"

#include <iostream>
#include <stdexcept>

int main() {
    try {
        return read_port(0);
    } catch (const std::out_of_range &) {
        std::cout << "bad port\n";
    }
}
