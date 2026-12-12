// 对应《A Tour of C++》§4.6.3，必需操作；原书第 52 页。
// 来源说明：特殊成员对照：标准容器管理资源，原书 X/Y 与转换数据见文档。
// 协调特殊成员操作，用默认实现复用成员资源语义，并用 explicit 限制转换。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

class Vector {
public:
    // 显式声明其他构造后仍需要这项，才能无实参创建空对象。
    Vector() = default;
    // 大小构造不作为隐式 int 到 Vector 转换；直接初始化 Vector(7) 仍允许。
    explicit Vector(int size) : elements_(checked_size(size)) {}
    // 默认逐成员复制调用 vector 的深复制；拥有资源的标准成员已经提供正确语义。
    Vector(const Vector&) = default;
    // 默认移动转移成员 vector 的资源；为便于教学，这里显式写出配套的特殊成员声明。
    Vector(Vector&&) noexcept = default;
    Vector& operator=(const Vector&) = default;
    Vector& operator=(Vector&&) noexcept = default;
    // 成员 vector 自动释放元素；可省去手写的复制、移动和析构声明，采用零规则。
    ~Vector() = default;
    std::size_t size() const noexcept { return elements_.size(); }
private:
    static std::size_t checked_size(int size) {
        // 先检查构造参数，再转为无符号长度，以建立不变式；失败不会留下完整的外层对象。
        if (size < 0) { throw std::length_error{"negative size"}; }
        return static_cast<std::size_t>(size);
    }
    std::vector<double> elements_;
};

int main() {
    // 编译时确认禁止隐式转换，同时保留明确的直接构造用法。
    static_assert(!std::is_convertible<int, Vector>::value, "explicit conversion required");
    static_assert(std::is_copy_constructible<Vector>::value, "copy expected");
    // 核对类型公开的移动异常契约，不是观察某次运行恰好没有异常。
    static_assert(std::is_nothrow_move_constructible<Vector>::value, "nonthrowing move expected");
    Vector direct(7);
    Vector copied{direct};
    // 初始化新对象选移动构造；下方对 assigned 的操作则是已有对象的复制赋值。
    Vector moved{std::move(copied)};
    Vector assigned;
    assigned = direct;
    // 验证接收者内容；不假定默认移动后成员 vector 的源对象一定为空。
    assert(moved.size() == 7 && assigned.size() == 7);
    std::cout << "direct=" << direct.size() << ", moved=" << moved.size()
              << ", assigned=" << assigned.size() << '\n';
    std::cout << "implicit int conversion=false\n";
}
