// 对应《A Tour of C++》第 3 版 §16.5（source_location）；书页 222。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
std::source_location log(std::string_view message,
                        std::source_location location = std::source_location::current())
{
    // 默认参数在调用点求值，记录调用者的位置。
    std::cout << location.file_name() << ':' << location.line() << ':' << location.column()
              << ' ' << location.function_name() << " | " << message << '\n';
    return location;
}
int main()
{
    const auto location = log("hello");
    assert(location.line() != 0 && std::string_view{location.file_name()}.ends_with(".cpp"));
    // 文件路径、列号和函数名格式由实现决定，不对其具体拼写作断言。
}
