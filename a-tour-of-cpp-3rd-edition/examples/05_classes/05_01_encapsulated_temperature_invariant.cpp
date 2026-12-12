// 对应《A Tour of C++》第三版 §5.1；书内第 53 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Temperature {
public:
    // 构造时检查约束，拒绝越界值和 NaN。
    explicit Temperature(double celsius) : celsius_{celsius} {
        if (!(celsius >= -273.15)) { throw std::out_of_range{"temperature"}; }
    }
    double fahrenheit() const noexcept { return celsius_ * 1.8 + 32; }
private:
    double celsius_;
};

int main() {
    const Temperature freezing{0};
    assert(std::abs(freezing.fahrenheit() - 32) < 1e-10);
    std::cout << "freezing=" << freezing.fahrenheit() << '\n';
    bool rejected = false;
    try { const Temperature invalid{-300}; (void)invalid; }
    catch (const std::out_of_range&) { rejected = true; }
    assert(rejected); // 无效对象不能进入正常使用路径。
    std::cout << "invalid rejected=" << std::boolalpha << rejected << '\n';
}
