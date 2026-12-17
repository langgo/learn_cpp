/*
文件：examples/06_essential_operations/06_01_01_matched_special_members_default_and_delete.cpp
示例：成套声明特殊成员与独占资源的移动
作用：复制含容器的记录并转移独占整数，验证独立副本和不可复制的资源句柄。
知识点：
  - string 和 vector 自己管理数据，ValueRecord 可以直接使用编译器生成的复制、移动和析构。
  - delete 禁止复制；default 让编译器生成移动操作，其中的 unique_ptr 把资源交给目标。
  - 用类型特征可以在编译时检查：能不能复制，移动时会不会抛异常。
背景与标准：
  对应《A Tour of C++》第三版 §6.1.1；书内第 71 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入的运行补充，最低标准为 C++11。
*/

#include <cassert>

import std;

// string 和 vector 会各自复制、移动和释放数据；ValueRecord 不必再手写这些特殊成员。
struct ValueRecord {
    std::vector<int> values;
    std::string name;
};

// 只有一个 UniqueNumber 负责释放这个整数；不能复制，移动会把释放责任交给目标。默认构造后或移动后的对象可以为空。
class UniqueNumber {
public:
    UniqueNumber() = default;
    explicit UniqueNumber(int value) : value_{new int{value}} {}

    UniqueNumber(const UniqueNumber&) = delete;
    UniqueNumber& operator=(const UniqueNumber&) = delete;

    // 已经声明了复制和析构，编译器不会自动补出移动操作，所以这里也明确声明移动构造和移动赋值。
    UniqueNumber(UniqueNumber&&) noexcept = default;
    UniqueNumber& operator=(UniqueNumber&&) noexcept = default;

    ~UniqueNumber() = default;

    // 前提：当前对象持有整数；默认构造后或资源被移走后不能直接调用。
    int value() const { assert(value_); return *value_; }

private:
    std::unique_ptr<int> value_;
};

int main() {
    static_assert(!std::is_copy_constructible<UniqueNumber>::value, "unique ownership");
    static_assert(std::is_nothrow_move_constructible<UniqueNumber>::value, "safe transfer");

    const ValueRecord original{{1, 2}, "record"};
    auto copy = original;
    copy.values[0] = 9;

    UniqueNumber number{7};

    // std::move 让这次初始化可以选择移动构造；真正把整数交给 moved 的是 unique_ptr 的移动操作。
    UniqueNumber moved{std::move(number)};

    assert(original.values[0] == 1 && moved.value() == 7);

    std::cout << "independent copy=" << original.values[0] << ',' << copy.values[0] << '\n';
    std::cout << "unique value=" << moved.value() << '\n';
}
