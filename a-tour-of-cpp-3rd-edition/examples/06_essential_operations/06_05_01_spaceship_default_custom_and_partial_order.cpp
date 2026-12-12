// 对应《A Tour of C++》第三版 §6.5.1；书内第 81 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;

struct Key {
    int group;
    int item;
    auto operator<=>(const Key&) const = default; // 按声明顺序逐项比较，并得到 ==。
};

struct Rank {
    int value;
    std::strong_ordering operator<=>(const Rank& other) const noexcept {
        return value <=> other.value; // 左操作数与右操作数比较，方向不能颠倒。
    }
    bool operator==(const Rank& other) const noexcept { return value == other.value; }
};

int main() {
    const Key first{1, 9};
    const Key copy = first;
    const Key later{2, 0};
    assert(first == copy && first <= copy && first < later && later > first);
    assert(!(first != copy) && later >= first);
    const Rank low{1};
    const Rank high{2};
    assert(low < high && low != high && (low <=> high) < 0);
    std::cout << "default less=" << std::boolalpha << (first < later)
              << ", custom less=" << (low < high) << '\n';
    const std::string longer = "asdfghjkl";
    const std::string prefix = "asdfghjk";
    assert(longer != prefix && longer > prefix);
    std::cout << "string equal=" << (longer == prefix) << ", three-way equal=" << ((longer <=> prefix) == 0) << '\n';
    const double nan = std::numeric_limits<double>::quiet_NaN();
    assert((nan <=> 1.0) == std::partial_ordering::unordered);
    std::cout << "nan unordered=" << ((nan <=> 1.0) == std::partial_ordering::unordered) << '\n';
}
