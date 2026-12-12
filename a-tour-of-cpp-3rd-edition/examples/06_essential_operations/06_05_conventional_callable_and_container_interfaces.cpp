// 对应《A Tour of C++》第三版 §6.5；书内第 81 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Scale {
public:
    explicit Scale(int factor) : factor_{factor} {}
    int operator()(int value) const noexcept { return value * factor_; }
private:
    int factor_;
};

int main() {
    std::vector<int> values{1, 2, 3};
    std::transform(values.begin(), values.end(), values.begin(), Scale{2});
    // 算法依赖可调用接口，输出范围已有足够元素。
    const int total = std::accumulate(values.begin(), values.end(), 0);
    assert(total == 12 && values.size() == 3);
    std::cout << "size=" << values.size() << ", transformed sum=" << total << '\n';
}
