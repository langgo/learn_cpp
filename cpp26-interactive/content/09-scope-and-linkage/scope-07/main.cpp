#include <iostream>

namespace measurement {
int units{10};
const char label[]{"length"};
}

int main() {
    namespace m = measurement;
    std::cout << m::units << "\n";
    {
        // 仅引入一个指定名字，不引入整个命名空间。
        using measurement::units;
        std::cout << units << "\n";
    }
    {
        // using 指令只在这个教学块内影响未限定名字查找。
        using namespace measurement;
        std::cout << label << ": " << units << "\n";
    }
}
