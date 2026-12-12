// 对应《A Tour of C++》第三版 §9.3.1；原书第 121—122 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    using namespace std::literals::string_literals;
    using namespace std::literals::string_view_literals;
    using namespace std::literals::complex_literals;
    using namespace std::literals::chrono_literals;
    // 后缀不能写成 std::s；只在所需作用域引入它们。
    const auto text = "Cat"s;
    const auto view = "Dog"sv;
    const auto number = 2.0 + 3i;
    const auto delay = 2s;
    std::pmr::monotonic_buffer_resource resource;
    std::pmr::string buffered{"text", &resource};
    assert(text.size() == 3 && view.size() == 3 && number.imag() > 2.99 && number.imag() < 3.01);
    std::cout << text << ' ' << view << "; seconds: " << delay.count()
              << "; pi > 3: " << std::boolalpha << (std::numbers::pi > 3)
              << "; pmr: " << buffered << '\n';
}
