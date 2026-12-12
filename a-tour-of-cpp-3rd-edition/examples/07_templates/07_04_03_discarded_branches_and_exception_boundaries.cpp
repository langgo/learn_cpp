// 对应《A Tour of C++》第三版 §7.4.3，书第 101 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：编译期 if。
#include <cassert>
import std;

void process(int& target) { ++target; }
void process(std::string& target)
{
    if (target.empty()) throw std::runtime_error{"empty string"};
    target += '!';
}

template<typename T>
void update(T& target)
{
    if constexpr (std::is_trivially_copyable_v<T>) {
        process(target);
        std::cout << "direct\n";
    } else {
        // try/catch 必须完整地属于同一个分支，不能按条件拼接语法。
        try { process(target); std::cout << "guarded\n"; }
        catch (const std::runtime_error&) { std::cout << "caught empty string\n"; }
    }
}

template<typename T>
std::size_t logical_size(const T& value)
{
    if constexpr (std::is_integral_v<T>) return 1;
    else return value.size();
}

int main()
{
    int number = 4;
    std::string word = "type";
    std::string empty;
    update(number);
    update(word);
    update(empty);
    assert(number == 5 && word == "type!");
    assert(logical_size(number) == 1 && logical_size(word) == 5);
    std::cout << number << ' ' << word << '\n';
}
