/*
文件：examples/06_essential_operations/06_05_02_container_size_iterators_and_range_for.cpp
示例：容器接口、可修改遍历与只读范围 for
作用：通过下标和迭代器修改 Numbers，再排序并通过 const 引用输出全部元素。
知识点：
  - size() 告诉调用者有几个元素，begin()/end() 告诉算法从哪里开始和停止。
  - const 版本的 begin/end 返回只读迭代器；cbegin/cend 则明确要求只读遍历。
  - sort 需要能直接跳到指定位置的随机访问迭代器；范围 for 只通过起止位置逐项遍历。
背景与标准：
  对应《A Tour of C++》第三版 §6.5.2；书内第 83 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Numbers {
public:
    Numbers(std::initializer_list<int> values) : values_{values} {}

    std::size_t size() const noexcept { return values_.size(); }

    // 下标访问实际调用 at，越界就抛异常；看到 [] 不能直接认为它不检查边界。
    int& operator[](std::size_t index) { return values_.at(index); }
    std::vector<int>::iterator begin() noexcept { return values_.begin(); }
    std::vector<int>::iterator end() noexcept { return values_.end(); }
    std::vector<int>::const_iterator begin() const noexcept { return values_.begin(); }
    std::vector<int>::const_iterator end() const noexcept { return values_.end(); }
    std::vector<int>::const_iterator cbegin() const noexcept { return values_.cbegin(); }
    std::vector<int>::const_iterator cend() const noexcept { return values_.cend(); }

private:
    std::vector<int> values_;
};

int main() {
    Numbers numbers{3, 1, 2};
    for (std::size_t index = 0; index < numbers.size(); ++index) { numbers[index] *= 2; }
    for (auto it = numbers.begin(); it != numbers.end(); ++it) { *it += 1; }
    std::sort(numbers.begin(), numbers.end()); // 本序列提供随机访问迭代器。

    assert(std::is_sorted(numbers.cbegin(), numbers.cend()));

    // view 是 const 引用，所以调用只读版本的 begin/end；循环可以读取元素，不能改写元素。
    const Numbers& view = numbers;

    std::cout << "size=" << view.size() << ':';

    for (int value : view) { std::cout << ' ' << value; }

    std::cout << '\n';
}
