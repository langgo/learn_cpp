/*
文件：examples/04_error_handling/04_05_02_static_assertions_and_generic_type_requirements.cpp
示例：编译期断言与模板整数类型要求
作用：在编译时检查速度关系、整数范围和 twice 的参数类型，再计算 21 的两倍。
知识点：
  - static_assert 的条件必须能在编译时算出，条件为假就编译失败。
  - 这里要求特定整数宽度，不代表所有 C++ 实现都用相同大小的整数。
  - std::integral 检查是否为整数类型，不检查某个输入相加会不会超出范围。
背景与标准：
  对应《A Tour of C++》第三版 §4.5.2；书内第 50 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

import std;

constexpr double kLightSpeed = 299792.458; // 单位 km/s。
constexpr double kLocalLimit = 160.0 / (60 * 60);

static_assert(kLocalLimit < kLightSpeed, "local limit exceeds light speed");
static_assert(sizeof(int) >= 4, "integers are too small"); // 这是程序的要求，并非所有 C++ 实现都保证满足。
static_assert(std::numeric_limits<unsigned>::digits >= 16); // C++17 可省略消息。

// T 必须是整数类型，有符号加法不能超出结果类型的范围；本例只检查输入 21。
template<class T>
constexpr T twice(T value) {
    // 编译器生成这个函数模板的具体版本后才检查此处；它不是参与重载筛选的 requires。
    static_assert(std::integral<T>, "twice requires an integral type");

    return value + value;
}

int main() {
    static_assert(twice(21) == 42);

    std::cout << "static checks passed; twice=" << twice(21) << '\n';
}
