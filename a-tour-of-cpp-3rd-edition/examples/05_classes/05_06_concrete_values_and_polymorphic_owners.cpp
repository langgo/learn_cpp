/*
文件：examples/05_classes/05_06_concrete_values_and_polymorphic_owners.cpp
示例：可复制的具体值与借用的多态接口
作用：复制 42 米的 Distance，用 unique_ptr 管理 MeterDisplay，再通过 Display 引用显示这个距离副本。
知识点：
  - 复制 Distance 会复制整数成员，两个距离对象各自保存数据。
  - Display 只规定显示接口，MeterDisplay 实现它，引用仍访问这个派生对象。
  - unique_ptr 负责删除显示对象，引用不负责释放，使用时显示对象必须还在。
背景与标准：
  对应《A Tour of C++》第三版 §5.6；书内第 69 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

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
    // 调用时只读传入的距离，不保存它的地址，也不负责释放它。
    virtual void show(const Distance& distance) const = 0;

    virtual ~Display() = default;
};

class MeterDisplay final : public Display {
public:
    void show(const Distance& distance) const override { 
        std::cout << distance.meters() << " meters\n"; 
    }
};

int main() {
    const Distance distance{42};
    const auto copy = distance; // 具体值按成员复制。
    auto display = std::make_unique<MeterDisplay>();
    const Display& interface = *display; // 引用只访问原显示对象，display 仍负责删除它。

    assert(copy.meters() == distance.meters());

    // 这里会调用 MeterDisplay::show；显示对象和距离副本都还在，可以安全读取。
    interface.show(copy);
}
