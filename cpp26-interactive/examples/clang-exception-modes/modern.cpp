#include "port.hpp"

#include <iostream>

int main() {
    int port = 80;
    if (!try_port(0, port)) {
        std::cout << "default " << port << '\n';
    }
}
