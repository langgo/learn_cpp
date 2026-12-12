// 对应《A Tour of C++》第三版 §5.6；书内第 69 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

class Distance {
public:
    explicit Distance(int meters) : meters_{meters} {}
    int meters() const noexcept { return meters_; }
private:
    int meters_;
};

class Display {
public:
    virtual void show(const Distance& distance) const = 0;
    virtual ~Display() = default;
};

class MeterDisplay final : public Display {
public:
    void show(const Distance& distance) const override { std::cout << distance.meters() << " meters\n"; }
};

int main() {
    const Distance distance{42};
    const auto copy = distance; // 具体值按成员复制。
    auto display = std::make_unique<MeterDisplay>();
    const Display& interface = *display; // 引用只借用，unique_ptr 保留所有权。
    assert(copy.meters() == distance.meters());
    interface.show(copy);
}
