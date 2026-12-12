// 对应《A Tour of C++》第三版 §8.2.5，书第 110 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：概念与 auto。
#include <cassert>
import std;

template<typename T>
concept Number = std::integral<T> || std::floating_point<T>;

auto twice(Number auto value) { return value + value; }
auto thrice(auto value) { return value + value + value; }
// 返回约束检查 return 表达式推导的类型，错误定位在结果产生处。
Number auto number_result(int value) { return twice(value); }

struct LocalChannel {
    bool open() const { return true; }
};

template<typename T>
concept Channel = requires(const T& value) {
    { value.open() } -> std::same_as<bool>;
};

LocalChannel open_channel() { return {}; }

int main()
{
    Number auto number = number_result(7);
    // 受约束变量检查初始化结果的类型，不检查通道运行期状态。
    Channel auto channel = open_channel();
    const auto text = thrice(std::string{"Hello "});
    static_assert(std::is_same_v<decltype(number), int>);
    assert(number == 14 && channel.open() && text == "Hello Hello Hello ");
    std::cout << number << '\n' << text << '\n';
    std::cout << std::boolalpha << "channel=" << channel.open() << '\n';
}
