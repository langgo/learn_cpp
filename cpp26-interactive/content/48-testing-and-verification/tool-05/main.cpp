#include <iostream>
#include <source_location>

void report(std::source_location location = std::source_location::current()) {
    const auto here = std::source_location::current();
    const bool has_lines = location.line() > 0 && here.line() > 0;
    std::cout << std::boolalpha << has_lines << " "
              << (has_lines && location.line() != here.line()) << "\n";
}

int main() {
    // 分别观察实现能否报告行号，以及调用处与函数体是否处在不同行。
    report();
}
