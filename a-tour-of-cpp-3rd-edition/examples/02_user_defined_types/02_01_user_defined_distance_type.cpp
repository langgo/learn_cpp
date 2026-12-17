/*
文件：examples/02_user_defined_types/02_01_user_defined_distance_type.cpp
示例：距离值类型与受控整数转换
作用：把 12 米和 8 米分别存进 Distance，相加后得到一个 20 米的距离对象。
知识点：
  - Distance 用整数保存米数，调用者通过 metres() 读取，不能直接修改私有成员。
  - explicit 阻止整数自动转成 Distance；要显式创建对象，例如 Distance{12} 或 Distance(12)。
  - 加法返回新对象，不修改输入；constexpr 允许符合条件的调用在编译时计算。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.1，原书第 21–22 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。
*/

#include <cassert>

import std;

class Distance {
public:
    // 构造函数标成 explicit，整数不会自动转成 Distance；创建对象要写 Distance{12} 或 Distance(12)。
    explicit constexpr Distance(int metres) : metres_{metres} {}

    constexpr int metres() const { return metres_; }

private:
    int metres_;
};

// 返回一个新的距离对象，不改输入；米数相加不能超出 int 的范围。
constexpr Distance operator+(Distance left, Distance right)
{
    // 先读出两个米数，再用和值创建 Distance。
    return Distance{left.metres() + right.metres()};
}

int main()
{
    const Distance first{12};
    const Distance second{8};
    const Distance total{first + second};

    assert(total.metres() == 20);

    std::cout << "distance = " << total.metres() << " m\n";
}
