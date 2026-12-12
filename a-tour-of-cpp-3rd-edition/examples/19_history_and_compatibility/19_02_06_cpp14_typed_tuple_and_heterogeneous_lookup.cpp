// 对应《A Tour of C++》第 3 版 §19.2.6（C++14 Standard-Library Components）；原书第 266 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    const std::tuple<int, std::string> value{42, "answer"};
    std::map<std::string, int, std::less<>> table{{"answer", 42}};
    // 透明比较器允许异构查找，不要求调用者先构造 string。
    const auto found = table.find("answer");
    std::shared_timed_mutex mutex; // C++14 类型；shared_mutex 到 C++17 才加入。
    std::shared_lock<std::shared_timed_mutex> lock{mutex};
    assert(found != table.end() && found->second == std::get<int>(value));
    std::cout << std::get<std::string>(value) << '=' << found->second << '\n';
}
