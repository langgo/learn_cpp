// 对应《A Tour of C++》§1.4，原书第 3–5 页。
// 来源说明：原例补全：保留按值字符串重载和字面量调用；函数体及验证是补全。
// 教学重点：先声明后调用、函数类型、实参转换与重载选择。

#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <type_traits>

// 声明给出调用所需的类型；定义可以出现在后面。
double square(double value);
// 同名函数用参数类型区分重载；三个 print 都保持“输出实参”的操作含义。
void print(int value);
void print(double value);
void print(std::string value);

int main()
{
    // 取函数地址得到函数指针；decltype 取得类型，static_assert 在编译期核对签名。
    static_assert(std::is_same<decltype(&square), double (*)(double)>::value,
                  "function pointer type");
    // 整数字面量的类型是 int，优先选择精确匹配的 print(int)。
    print(42);
    // 无后缀的浮点字面量是 double，选择 print(double)。
    print(9.65);
    // 字符串字面量隐式构造 std::string，按原书方式传给按值重载。
    print("D is for Digital");
    // 标准 sqrt 接受整数并按 double 计算，结果仍用 double 保存。
    const double root{std::sqrt(2)};
    // 用范围检查确认平方根的大致值，不依赖浮点精确相等。
    assert(root > 1.4 && root < 1.5);
    // square 的形参明确是 double，此处的整数 3 在传参时隐式转换。
    std::cout << "square(3) = " << square(3) << '\n';
}

double square(double value)
{
    return value * value;
}

void print(int value)
{
    std::cout << "int: " << value << '\n';
}

void print(double value)
{
    std::cout << "double: " << value << '\n';
}

// 按值参数拥有自己的字符串；与原书 print(string) 的接口一致。
void print(std::string value)
{
    std::cout << "string: " << value << '\n';
}
