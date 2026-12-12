// 对应《A Tour of C++》第三版 §4.5.1；书内第 49 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

std::size_t checked_length(const char* text) {
    assert(text != nullptr); // 这是调用者必须满足的前置条件；NDEBUG 会移除检查。
    return std::strlen(text);
}

int main() {
    int increments = 0;
    ++increments; // 必要动作放在断言之外，发布构建中也会执行。
    assert(increments == 1);
    const auto length = checked_length("C++");
    if (length != 3 || increments != 1) return 1; // 显式校验也用于 NDEBUG 验证。
#ifdef NDEBUG
    std::cout << "assert enabled=false\n";
#else
    std::cout << "assert enabled=true\n";
#endif
    std::cout << "length=" << length << " increments=" << increments << '\n';
}
