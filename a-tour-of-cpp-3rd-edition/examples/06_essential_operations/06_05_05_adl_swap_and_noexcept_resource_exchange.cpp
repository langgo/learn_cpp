// 对应《A Tour of C++》第三版 §6.5.5；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

namespace learning {
class Buffer {
public:
    Buffer(std::initializer_list<int> values) : values_{values} {}
    int first() const { return values_.at(0); }
    void swap(Buffer& other) noexcept { values_.swap(other.values_); }
private:
    std::vector<int> values_; // 默认分配器下交换资源表示，不逐项复制。
};
void swap(Buffer& left, Buffer& right) noexcept { left.swap(right); }
}

int main() {
    learning::Buffer left{1, 2};
    learning::Buffer right{8, 9, 10};
    using std::swap;
    static_assert(noexcept(swap(left, right)), "resource exchange must not throw");
    swap(left, right); // ADL 选择同一命名空间的专用交换。
    assert(left.first() == 8 && right.first() == 1);
    std::cout << "left=" << left.first() << ", right=" << right.first() << '\n';
}
