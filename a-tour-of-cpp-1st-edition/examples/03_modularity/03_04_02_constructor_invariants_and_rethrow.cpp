// 对应《A Tour of C++》§3.4.2，不变式；原书第 29 页。
// 来源说明：存储对照：保留负大小拒绝和重抛，标准容器代替原书裸数组。
// 构造函数建立大小不变式；不能恢复的中间层记录后重新抛出异常。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

class Vector {
public:
    // 先调用 checked_size，再构造成员；无效参数在分配存储之前被拒绝。
    explicit Vector(int size) : elements_(checked_size(size)) {}
    std::size_t size() const noexcept { return elements_.size(); }
private:
    static std::size_t checked_size(int size) {
        // 本例拒绝负数、允许零；异常消息补足原书省略的标准异常构造实参。
        if (size < 0) { throw std::length_error{"negative Vector size"}; }
        // 非负条件已经验证，才把有符号大小转成容器使用的无符号类型。
        return static_cast<std::size_t>(size);
    }
    // 有效对象由标准容器拥有与大小一致的存储；若分配失败，构造也不会完成。
    std::vector<double> elements_;
};

void build_vector(int size) {
    try {
        Vector values(size);
        std::cout << "size=" << values.size() << '\n';
    } catch (const std::length_error&) {
        std::cout << "local: length error\n";
        // 重新抛出当前正在处理的异常，保持原异常对象和类型，交给更外层决定恢复。
        throw;
    }
}

int main() {
    try {
        build_vector(-27);
    } catch (const std::length_error& error) {
        // 调用层处理重抛的异常；中间层只记录错误，不继续执行未完成的构造任务。
        std::cout << "caller: " << error.what() << '\n';
    }
    const Vector empty(0);
    // 检查零长度对象有效，避免把“非负”误解为“严格为正”。
    assert(empty.size() == 0);
    build_vector(3);
}
