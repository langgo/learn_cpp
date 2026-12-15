#include "report.hpp"

#include <iostream>

int main() {
#ifdef COURSE_TRACE_MAIN
    std::cerr << "main entered\n";
#endif
    std::cout << read_report() << '\n';
}
