// 对应《A Tour of C++》第 3 版 §16.3.3（function）；书页 217。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
int length(const std::string& text) { return static_cast<int>(text.size()); }
int main()
{
    std::function deduced{length}; // 推导出 int(const string&) 签名。
    std::function<int(int)> operation = [](int value) { return value * 2; };
    const int doubled = operation(3);
    operation = [](int value) { return value + 5; }; // 擦除具体 callable 类型。
    assert(deduced("fish") == 4 && doubled == 6 && operation(3) == 8);
    std::cout << "length=" << deduced("fish") << " double=" << doubled
              << " add=" << operation(3) << '\n';
    std::function<void()> empty;
    try {
        empty(); // 空 function 调用抛 bad_function_call。
        return 1;
    } catch (const std::bad_function_call&) {
        std::cout << "empty target caught\n";
    }
}
