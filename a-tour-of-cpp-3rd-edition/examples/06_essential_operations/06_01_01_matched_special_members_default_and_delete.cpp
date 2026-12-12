// 对应《A Tour of C++》第三版 §6.1.1；书内第 71 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

struct ValueRecord {
    std::vector<int> values;
    std::string name;
}; // Rule of Zero：全部特殊成员交给已有资源成员。

class UniqueNumber {
public:
    UniqueNumber() = default;
    explicit UniqueNumber(int value) : value_{new int{value}} {}
    UniqueNumber(const UniqueNumber&) = delete;
    UniqueNumber& operator=(const UniqueNumber&) = delete;
    UniqueNumber(UniqueNumber&&) noexcept = default;
    UniqueNumber& operator=(UniqueNumber&&) noexcept = default;
    ~UniqueNumber() = default;
    int value() const { assert(value_); return *value_; }
private:
    std::unique_ptr<int> value_; // 独占资源，禁止逐个复制指针。
};

int main() {
    static_assert(!std::is_copy_constructible<UniqueNumber>::value, "unique ownership");
    static_assert(std::is_nothrow_move_constructible<UniqueNumber>::value, "safe transfer");
    const ValueRecord original{{1, 2}, "record"};
    auto copy = original;
    copy.values[0] = 9;
    UniqueNumber number{7};
    UniqueNumber moved{std::move(number)};
    assert(original.values[0] == 1 && moved.value() == 7);
    std::cout << "independent copy=" << original.values[0] << ',' << copy.values[0] << '\n';
    std::cout << "unique value=" << moved.value() << '\n';
}
