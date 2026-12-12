// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.2，原书第 186—188 页。
#include <cassert>
import std;

struct Reading { int location; int temperature; int humidity; int air_pressure; };
double average_temperature(const std::vector<Reading>& readings)
{
    if (readings.empty()) throw std::invalid_argument{"no readings"};
    double sum = 0;
    // 普通结构体使用成员投影，不能假定满足 tuple 的 get 接口。
    for (int temperature : readings | std::views::transform(&Reading::temperature)) sum += temperature;
    return sum / static_cast<double>(readings.size());
}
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
    std::ranges::filter_view filtered{values, odd};
    std::ranges::take_view first{filtered, 3};
    print_values("odd", first);
    print_values("all", std::views::all(values));
    print_values("squared", values | std::views::transform([](int value) { return value * value; }));
    print_values("take while", values | std::views::take_while([](int value) { return value < 4; }));
    print_values("drop", values | std::views::drop(3));
    print_values("drop while", values | std::views::drop_while([](int value) { return value < 4; }));
    const std::vector<std::vector<int>> nested{{1, 2}, {3}};
    print_values("joined", nested | std::views::join);
    const std::string text{"red,blue,green"};
    std::cout << "split:";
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
