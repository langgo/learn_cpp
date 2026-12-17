/*
文件：examples/06_essential_operations/06_02_01_deep_copy_and_allocate_before_commit.cpp
示例：独占数组的深拷贝与先分配后提交
作用：复制和赋值 RawBuffer，修改副本后验证原数据与副本各自独立，并验证自赋值后数据仍然保留。
知识点：
  - RawBuffer 自己释放裸数组，因此复制时必须新建数组，或明确禁止复制。
  - 深拷贝为副本分配独立数组，而非只复制地址。
  - 新数组先由临时 unique_ptr 持有；申请失败不会改掉目标原值。
背景与标准：
  对应《A Tour of C++》第三版 §6.2.1；书内第 75 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 每个对象负责释放自己的 double 数组。空对象的 size_ 是 0、elements_ 是 nullptr；复制会新建另一份数组。
class RawBuffer {
public:
    RawBuffer() noexcept = default;
    RawBuffer(std::initializer_list<double> values) : size_{values.size()} {
        std::unique_ptr<double[]> fresh{size_ ? new double[size_] : nullptr};
        std::size_t index = 0;
        for (double value : values) { fresh[index++] = value; }
        elements_ = fresh.release(); // 完整初始化后才接管数组。
    }

    // 复制构造必须复制数组元素；直接复制 elements_ 会让两个对象重复释放同一数组。
    RawBuffer(const RawBuffer& other) : size_{other.size_} {
        std::unique_ptr<double[]> fresh{size_ ? new double[size_] : nullptr};
        for (std::size_t index = 0; index < size_; ++index) { fresh[index] = other.elements_[index]; }
        elements_ = fresh.release();
    }

    // 允许把对象赋给它自己；新数组申请失败时，目标原来的数据不变。返回 *this 便于连续赋值。
    RawBuffer& operator=(const RawBuffer& other) {
        if (this == &other) { return *this; }

        // 新数组先由 fresh 持有；所有元素复制完后，再把数组交给当前对象。
        std::unique_ptr<double[]> fresh{other.size_ ? new double[other.size_] : nullptr};
        for (std::size_t index = 0; index < other.size_; ++index) { fresh[index] = other.elements_[index]; }

        // 新数组已经准备好，现在才删除旧数组，再保存新地址和大小。
        delete[] elements_;
        elements_ = fresh.release();
        size_ = other.size_;
        return *this;
    }

    // 这里显式禁止移动；以右值直接初始化时，不能假定会退回到复制构造。
    RawBuffer(RawBuffer&&) = delete;
    RawBuffer& operator=(RawBuffer&&) = delete;

    // 释放本对象独占的数组，不影响深拷贝得到的其他对象。
    ~RawBuffer() { delete[] elements_; }

    // 两个下标重载都要求 index < size_；assert 是调试检查。
    double& operator[](std::size_t index) { assert(index < size_); return elements_[index]; }
    const double& operator[](std::size_t index) const { assert(index < size_); return elements_[index]; }
    std::size_t size() const noexcept { return size_; }

    // 可以用这个地址读取或比较数组，但不能用它删除数组；对象析构或换掉数组后，旧地址不能再用。
    const double* data() const noexcept { return elements_; }

private:
    double* elements_ = nullptr;
    std::size_t size_ = 0;
};

int main() {
    RawBuffer original{1, 2, 3};
    RawBuffer copy{original};
    RawBuffer assigned{8};
    assigned = original;
    copy[0] = 9;
    const RawBuffer* alias = &assigned;
    assigned = *alias; // 通过别名验证自赋值，不能释放自己的源数组。

    assert(original.data() != copy.data() && assigned.data() != original.data());
    assert(std::abs(original[0] - 1) < 1e-10 && std::abs(copy[0] - 9) < 1e-10);
    assert(assigned.size() == 3);

    std::cout << "original=" << original[0] << ", copy=" << copy[0] << '\n';
    std::cout << "assigned size=" << assigned.size() << ", self assignment=" << assigned[0] << '\n';
}
