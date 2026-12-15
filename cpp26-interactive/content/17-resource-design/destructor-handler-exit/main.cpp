#include <iostream>
#include <stdexcept>

struct LegacyWriter {
    ~LegacyWriter() noexcept(false) {
        throw std::runtime_error{"close failed"};
    }
};

struct Export {
    LegacyWriter writer;

    ~Export() noexcept(false) try {
    } catch (const std::runtime_error &error) {
        // 捕获时成员销毁已经开始，日志只读取异常对象。
        std::cout << error.what() << '\n';
        return;
    }
};

int main() {
    try {
        {
            Export output;
        }
        std::cout << "next export\n";
    } catch (const std::runtime_error &) {
        std::cout << "caller caught\n";
    }
}
