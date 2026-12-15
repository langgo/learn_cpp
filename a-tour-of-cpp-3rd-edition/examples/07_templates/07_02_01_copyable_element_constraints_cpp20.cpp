/*
文件：examples/07_templates/07_02_01_copyable_element_constraints_cpp20.cpp
示例：默认初始化与可复制元素的概念约束
作用：验证整数满足 Element、线程不满足，再复制整数容器并检查值独立。
知识点：
  - Element 要求元素既能复制，也能不传参数就创建。
  - 指定的元素类型不满足概念，编译器就拒绝创建这个类模板实例。
  - 可复制容器成员使默认复制得到独立元素值。
背景与标准：
  对应《A Tour of C++》第三版 §7.2.1，书第 89 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：受约束的模板实参。
*/

#include <cassert>

import std;

// 容器要能创建指定数量的默认元素，也要能复制，所以把这两个要求写在 Element 中。
template<typename T>
concept Element = std::copyable<T> && std::default_initializable<T>;

template<Element T>
struct CopyVector {
    // values(size) 会创建 size 个默认元素，因此 T 必须支持默认初始化。
    explicit CopyVector(std::size_t size) : values(size) {}
    std::vector<T> values;
};

int main()
{
    static_assert(Element<int>);

    // thread 不能复制，所以不满足 Element；这与当前有没有线程在运行无关。
    static_assert(!Element<std::thread>);

    CopyVector<int> first(2);
    first.values[0] = 9;
    auto second = first;
    second.values[0] = 3;

    assert(first.values[0] == 9 && second.values[0] == 3);

    std::cout << "copy independent: " << first.values[0] << ' ' << second.values[0] << '\n';
    std::cout << "thread rejected by Element\n";
}
