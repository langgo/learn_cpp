// 对应《A Tour of C++》第 3 版 §2.1，原书第 21–22 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

class Distance {
public:
    // explicit 要求调用者明确构造距离，防止把任意整数隐式当作距离。
    explicit constexpr Distance(int metres) : metres_{metres} {}
    constexpr int metres() const { return metres_; }
private:
    int metres_;
};

constexpr Distance operator+(Distance left, Distance right)
{
    return Distance{left.metres() + right.metres()};
}

int main()
{
    const Distance first{12};
    const Distance second{8};
    const Distance total{first + second};
    assert(total.metres() == 20);
    std::cout << "distance = " << total.metres() << " m\n";
}
