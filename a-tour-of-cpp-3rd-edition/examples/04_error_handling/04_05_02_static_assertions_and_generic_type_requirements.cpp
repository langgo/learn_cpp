// 对应《A Tour of C++》第三版 §4.5.2；书内第 50 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
import std;

constexpr double kLightSpeed = 299792.458; // 单位 km/s。
constexpr double kLocalLimit = 160.0 / (60 * 60);
static_assert(kLocalLimit < kLightSpeed, "local limit exceeds light speed");
static_assert(sizeof(int) >= 4, "integers are too small"); // 这是程序的要求，并非所有 C++ 实现都保证满足。
static_assert(std::numeric_limits<unsigned>::digits >= 16); // C++17 可省略消息。

template<class T>
constexpr T twice(T value) {
    static_assert(std::integral<T>, "twice requires an integral type");
    return value + value; // 这里只验证传入的 21，不承诺任意输入都不溢出。
}

int main() {
    static_assert(twice(21) == 42);
    std::cout << "static checks passed; twice=" << twice(21) << '\n';
}
