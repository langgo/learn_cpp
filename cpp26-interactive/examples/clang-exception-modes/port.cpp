#include "port.hpp"

#include <stdexcept>

int read_port(int raw) {
    int port = 0;
    if (!try_port(raw, port)) {
        throw std::out_of_range("port");
    }
    return port;
}
