// 对应《A Tour of C++》§5.6，原书第 66—67 页。
// 来源说明：递归对照：保留原参数类型与次序，合并原书 f/g 操作，并省去尾随空格。
// 学习重点：异类参数包的展开、递归和终止重载。
// 最低标准：C++11。参数包逐次展开，空参数重载终止递归。
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// 空参数重载是递归终点；先声明它，使模板中的递归调用能够找到它。
void write_values(std::ostream&) {}

// Head 表示首项类型，Tail 是剩余类型包；各项不需要转换为共同类型。
template<typename Head, typename... Tail>
void write_values(std::ostream& output, const Head& head, const Tail&... tail)
{
    // 每项都必须支持流插入；const 引用避免为输出复制任意大小的实参。
    output << head;
    // sizeof... 在编译期得到剩余参数数目；只在后面还有参数时输出分隔空格。
    if (sizeof...(tail) != 0) output << ' ';
    // tail... 展开剩余实参，再次选择相应重载；实例化发生在编译期，字符输出仍在运行期执行。
    write_values(output, tail...);
}

int main()
{
    std::ostringstream first;
    std::ostringstream second;
    // 混合 int、double 与字符串使用同一入口；同类数据列表通常优先考虑 initializer_list。
    write_values(first, 1, 2.2, "hello");
    write_values(second, 0.2, 'c', "yuck!", 0, 1, 2);
    // 字符串流把输出保存为文本；断言检查格式与参数顺序，不把输出的浮点文本当作浮点精确相等证明。
    assert(first.str() == "1 2.2 hello");
    assert(second.str() == "0.2 c yuck! 0 1 2");
    std::cout << "first: " << first.str() << '\n';
    std::cout << "second: " << second.str() << '\n';
}
