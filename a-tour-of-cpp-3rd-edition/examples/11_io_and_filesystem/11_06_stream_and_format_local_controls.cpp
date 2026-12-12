// 对应《A Tour of C++》第三版 §11.6；原书第 143—143 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::ostringstream stream;
    // 流精度持续有效；format 的说明符仅作用于对应字段。
    stream << std::fixed << std::setprecision(2) << 12.345 << ' ' << 12.345;
    const auto formatted = std::format("{:.2f} {}", 12.345, 12.345);
    assert(stream.str() == "12.35 12.35" && formatted == "12.35 12.345");
    std::cout << "stream: " << stream.str() << '\n' << "format: " << formatted << '\n';
}
