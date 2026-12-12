// 对应《A Tour of C++》第三版 §4.5.3；书内第 50 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;

int safe_size(const std::vector<int>& values) noexcept { return static_cast<int>(values.size()); }
void fail_task() { throw std::runtime_error{"task failed"}; }
void fatal_boundary() noexcept { fail_task(); } // 异常逃出 noexcept 函数会触发 terminate。
void recovered_boundary() noexcept {
    try { fail_task(); }
    catch (const std::runtime_error&) { std::cout << "handled inside noexcept\n"; }
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string_view{argv[1]} == "--terminate") {
        std::set_terminate([] {
            std::cerr << "terminate handler\n";
            std::_Exit(72); // 用单独进程验证终止边界；这里不保证展开整个栈。
        });
        fatal_boundary();
    }
    std::vector<int> values(3);
    std::iota(values.begin(), values.end(), 1); // 迭代器提供尾后位置，不访问 values[size()]。
    static_assert(noexcept(safe_size(values)));
    static_assert(!noexcept(fail_task()));
    assert(safe_size(values) == 3 && values.at(2) == 3);
    std::cout << "noexcept size=" << std::boolalpha << noexcept(safe_size(values)) << '\n';
    std::cout << "iota=" << values.at(0) << ',' << values.at(1) << ',' << values.at(2) << '\n';
    recovered_boundary();
}
