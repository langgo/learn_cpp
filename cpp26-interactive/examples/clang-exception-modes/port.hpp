#ifndef CPP_INTERACTIVE_PORT_HPP
#define CPP_INTERACTIVE_PORT_HPP

inline bool try_port(int raw, int &port) noexcept {
    if (raw < 1 || raw > 65535) {
        return false;
    }
    port = raw;
    return true;
}

int read_port(int raw);

#endif
