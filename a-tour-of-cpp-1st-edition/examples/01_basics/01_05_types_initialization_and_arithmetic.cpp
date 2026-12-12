// 对应《A Tour of C++》§1.5，原书第 5–7 页。
// 来源说明：运行对照：类型与算术主题来自原书；显式转换和集中输出是补充，原写法见文档。
// 教学重点：基础类型、列表初始化、通常算术转换、auto 与运算符的行为。

#include <cassert>
#include <complex>
#include <iostream>
#include <type_traits>
#include <vector>

int main()
{
    // 显式写类型并用花括号初始化；不同基础类型决定值域及允许的操作。
    bool enabled{true};
    char letter{'x'};
    int count{7};
    double value{2.2};
    // unsigned 在这里就是 unsigned int；适合本例非负的按位操作数。
    unsigned mask{6};
    // double 与 int 混合运算时，整数转成 double；复合赋值把结果存回 value。
    value += count;
    // 明确表示取整意图；列表初始化拒绝隐式的浮点到整数转换。
    count = static_cast<int>(value * count);
    // 这里核对转换后的整数结果；浮点转整数截去小数，且结果必须在 int 可表示范围内。
    assert(count == 64);
    // 直接写 int{7.2} 会因窄化被拒绝；显式转换先取得 int，表明有意截断。
    const int truncated{static_cast<int>(7.2)};
    // 相同的花括号记法可调用用户类型的构造函数；这里分别提供实部和虚部。
    const std::complex<double> number{1, 2};
    // vector 的列表初始化把六个整数作为六个元素。
    const std::vector<int> values{1, 2, 3, 4, 5, 6};
    // auto 从初始化器推导出 int，不是动态类型；后续赋值不能把变量类型变成别的类型。
    auto inferred = 123;
    static_assert(std::is_same<decltype(inferred), int>::value, "auto deduces int");
    // sizeof 以 C++ 字节计；char 的大小保证为 1，一个字节的位数由实现决定。
    static_assert(sizeof(char) == 1, "char is one C++ byte");
    // 前缀递增修改原变量；随后 %= 把求余结果存回同一变量。
    ++inferred;
    inferred %= 10;
    // 改变布尔输出格式，后续比较结果显示为 true 或 false。
    std::cout << std::boolalpha;
    std::cout << "enabled = " << enabled << ", letter = " << letter << '\n';
    std::cout << "mixed = " << value << ", converted = " << count << '\n';
    std::cout << "truncated = " << truncated << ", auto result = " << inferred << '\n';
    std::cout << "complex = " << number << ", vector size = " << values.size() << '\n';
    // 3U 是 unsigned 字面量；& 逐位计算，< 比较数值并产生 bool。
    std::cout << "bitwise and = " << (mask & 3U) << ", less = " << (2 < 3) << '\n';
    // int 的大小由实现决定，这一行是当前环境的结果，不是跨平台固定值。
    std::cout << "sizeof(char) = " << sizeof(char) << ", sizeof(int) = " << sizeof(int) << '\n';
}
