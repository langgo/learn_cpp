#include <iostream>
#include <sstream>
#include <iomanip>
#include <locale>

int main() {
    std::ostringstream output;
    output.imbue(std::locale::classic()); // 固定小数点等格式环境。
    auto flags = output.flags();
    auto precision = output.precision();
    output << std::fixed << std::setprecision(2) << 3.5 << " ";
    output << std::setprecision(1) << 3.5 << " ";
    output.flags(flags);
    output.precision(precision); // 恢复两种状态，不只清除 fixed。
    output << 3.5 << " ";
    output << std::hex << 16 << " " << std::dec << 16;
    std::cout << output.str() << "\n";
}
