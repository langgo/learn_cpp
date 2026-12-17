/*
文件：examples/08_concepts_and_generic_programming/08_04_recursive_parameter_packs_and_empty_cases_cpp20.cpp
示例：递归参数包与空实参终止方式
作用：递归输出不同类型的可打印实参，对比无参基例和编译期跳过空实参调用的写法。
知识点：
  - 参数包可以接收多个不同类型的实参，例如整数、浮点数和字符串。
  - 每次递归拆出一个 Head，其余 Tail 展开为下一次调用。
  - 递归版用无参函数结束；if constexpr 版在没有剩余参数时不再调用自己。
背景与标准：
  对应《A Tour of C++》第三版 §8.4，书第 114 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：可变参数模板。
*/

import std;

template<typename T>
concept Printable = requires(std::ostream& output, const T& value) {
    { output << value } -> std::same_as<std::ostream&>;
};

// 剩下的参数都打印完后，会调用这个无参函数结束递归；调用者也可以一开始就不传参数。
void print_recursive() {}

template<Printable Head, Printable... Tail>
void print_recursive(const Head& head, const Tail&... tail)
{
    std::cout << head << ' ';

    // 省略号展开剩余参数；最后一个 Head 打印后，Tail 可以为空。
    print_recursive(tail...);
}

// 调用时至少要有一个能输出的实参；内部不会发起无参调用，但外部仍不能无参调用这个版本。
template<Printable Head, Printable... Tail>
void print_nonempty(const Head& head, const Tail&... tail)
{
    std::cout << head << ' ';

    // 还有剩余参数才继续调用自己；最后一次不会调用无参版本。
    if constexpr (sizeof...(tail) > 0) print_nonempty(tail...);
}

int main()
{
    print_recursive("first:", 1, 2.2, std::string{"hello"});

    std::cout << '\n';

    print_nonempty("second:", 0.2, 'c', std::string{"yuck!"}, 0, 1, 2);

    std::cout << '\n';

    print_recursive();
}
