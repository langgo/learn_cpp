/*
文件：examples/14_ranges/14_02_views_adaptors_and_member_projection.cpp
示例：组合视图适配器并投影结构体成员
作用：用 1 到 6 演示筛选、平方、截取和反转，再展开嵌套序列、拆分文本、读取键值和温度，检查平均温度为 22。
知识点：
  - 视图通常在遍历时才筛选或计算，不会先把全部结果存进新容器。
  - 这里的左值容器视图使用原数据，不负责释放；原容器和访问位置必须仍有效。
  - keys、values、elements 读取 pair/tuple 中的项；普通结构体用成员指针读取字段。
  - take_while 一遇到不符合条件的值就结束，filter 还会继续找后面的匹配值。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §14.2，原书第 186—188 页。
*/

#include <cassert>

import std;

struct Reading { int location; int temperature; int humidity; int air_pressure; };

// 读取每条温度并返回平均值，不修改 readings；没有读数时抛出 invalid_argument，避免除以零。
double average_temperature(const std::vector<Reading>& readings)
{
    if (readings.empty()) throw std::invalid_argument{"no readings"};
    double sum = 0;

    // Reading 不是 tuple；通过成员指针取 temperature，不能直接用 elements<1>。
    for (int temperature : readings | std::views::transform(&Reading::temperature)) sum += temperature;
    return sum / static_cast<double>(readings.size());
}

// 打印 label 后遍历一遍；每个元素都要能用 cout 输出。输入流中的值读过以后就被消耗了。
// 函数不会保存传入的范围；打印期间原数据必须还在，访问位置也不能失效。
template<std::ranges::input_range R>
void print_values(const std::string& label, R&& range)
{
    std::cout << label << ':';
    for (const auto& value : range) std::cout << ' ' << value;
    std::cout << '\n';
}

int main()
{
    std::vector<int> values{1, 2, 3, 4, 5, 6};
    auto odd = [](int value) { return value % 2 != 0; };

    // filtered 和 first 直接读取 values；使用它们时 values 仍在，且没有插删元素。
    std::ranges::filter_view filtered{values, odd};
    std::ranges::take_view first{filtered, 3};
    print_values("odd", first);
    print_values("all", std::views::all(values));
    print_values("squared", values | std::views::transform([](int value) { return value * value; }));

    // 遇到 4 就停止，不会跳过 4 后再检查 5、6。
    print_values("take while", values | std::views::take_while([](int value) { return value < 4; }));
    print_values("drop", values | std::views::drop(3));
    print_values("drop while", values | std::views::drop_while([](int value) { return value < 4; }));
    const std::vector<std::vector<int>> nested{{1, 2}, {3}};
    print_values("joined", nested | std::views::join);
    const std::string text{"red,blue,green"};

    std::cout << "split:";

    // word 访问的是 text 中的一段字符，不是新建的 string；使用 word 时 text 必须还在。
    for (auto word : text | std::views::split(',')) {
        std::cout << ' ';
        for (char character : word) std::cout << character;
    }

    std::cout << '\n';

    auto counted = std::views::counted(values.begin(), 3);
    print_values("common", counted | std::views::common);
    print_values("reversed", values | std::views::reverse);
    const std::map<std::string, int> table{{"alpha", 10}, {"beta", 20}};
    print_values("keys", table | std::views::keys);
    print_values("values", table | std::views::values);
    const std::vector<std::tuple<int, int>> pairs{{1, 20}, {2, 24}};
    print_values("tuple temperatures", pairs | std::views::elements<1>);

    // ref_view 使用 values 的现有元素，不负责释放；视图还在不代表 values 也一定还在。
    std::ranges::ref_view referenced{values};

    assert(&*referenced.begin() == &values.front());

    const double average = average_temperature({{1, 20, 50, 1000}, {2, 24, 60, 1001}});

    assert(std::abs(average - 22.0) < 0.001);

    std::cout << "average=" << average << '\n';

    bool caught = false;
    try { static_cast<void>(average_temperature({})); }
    catch (const std::invalid_argument&) { caught = true; }

    assert(caught);
}
