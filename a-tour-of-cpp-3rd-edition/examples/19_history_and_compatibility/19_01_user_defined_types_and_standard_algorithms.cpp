// 对应《A Tour of C++》第 3 版 §19.1（History）；原书第 255 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

class Reading {
public:
    explicit Reading(int value) : value_{value} {}
    int value() const { return value_; }
private:
    int value_;
};
int main()
{
    std::vector<Reading> readings{Reading{3}, Reading{1}, Reading{2}};
    // 用户类型与通用算法组合：抽象机制和库共同演进。
    std::sort(readings.begin(), readings.end(), [](const Reading& left, const Reading& right) {
        return left.value() < right.value();
    });
    assert(readings.front().value() == 1 && readings.back().value() == 3);
    for (const auto& reading : readings) std::cout << reading.value() << ' ';
    std::cout << '\n';
}
