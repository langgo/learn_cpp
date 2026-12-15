#include "status.hpp"

#include <iostream>

int status = 0;

int main() {
#ifdef CALL_RESTORE
    restore();
#endif
    std::cout << status << '\n';
}
