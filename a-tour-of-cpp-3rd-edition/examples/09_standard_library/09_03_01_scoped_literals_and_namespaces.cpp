/*
文件：examples/09_standard_library/09_03_01_scoped_literals_and_namespaces.cpp
示例：在需要的作用域中启用字面量后缀
作用：用 s、sv、i 和时间后缀创建值，再输出数学常量的比较结果和使用指定内存资源的字符串。
知识点：
  - s、sv、i 和时间后缀各有对应的命名空间，使用前要引入。
  - 字符串字面量 "Dog" 会一直存在，因此 sv 创建的视图可以一直读取它。
  - pmr::string 使用指定的 memory_resource 分配和释放存储；资源对象必须比字符串晚销毁。
背景与标准：
  对应《A Tour of C++》第三版 §9.3.1；原书第 121—122 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    using namespace std::literals::string_literals;
    using namespace std::literals::string_view_literals;
    using namespace std::literals::complex_literals;
    using namespace std::literals::chrono_literals;

    // 使用 s 等后缀前先引入对应命名空间，后缀本身不能写成 std::s。
    const auto text = "Cat"s;

    // sv 直接读取字面量 "Dog" 的字符，不复制；这些字符会一直存在到程序结束。
    const auto view = "Dog"sv;
    const auto number = 2.0 + 3i;
    const auto delay = 2s;
    std::pmr::monotonic_buffer_resource resource;

    // buffered 会先销毁，resource 后销毁，所以字符串释放存储时资源对象仍在。
    std::pmr::string buffered{"text", &resource};

    assert(text.size() == 3 && view.size() == 3 && number.imag() > 2.99 && number.imag() < 3.01);

    std::cout << text << ' ' << view << "; seconds: " << delay.count()
              << "; pi > 3: " << std::boolalpha << (std::numbers::pi > 3)
              << "; pmr: " << buffered << '\n';
}
