// 最低标准：C++11
// 对应《A Tour of C++》§9.7，原书第 104—105 页。
// 落实按引用接收、按值返回，以及用容器管理容量和大小的建议。
#include <cassert>
#include <iostream>
#include <vector>

// const 引用借用输入，禁止通过该接口修改输入，也不会复制整个容器。
std::vector<int> doubled(const std::vector<int>& input)
{
    std::vector<int> result;
    // 结果数量已知，先预留容量；此时 result.size() 仍为 0，不能下标写入。
    // push_back 负责创建元素和增加大小；不需要手动 realloc 或管理对象析构。
    result.reserve(input.size());
    for (int value : input)
        result.push_back(value * 2);
    // 命名局部结果允许 NRVO；未消除时可移动，不需要显式 std::move(result)。
    return result; // 按值返回，允许消除拷贝或移动。
}

int main()
{
    const std::vector<int> input{1, 2, 3};
    auto result = doubled(input);
    // 验证独立结果的元素序列，不对容量增长策略或移动后源容器状态作假设。
    assert((result == std::vector<int>{2, 4, 6}));
    // resize 与 reserve 不同：扩展到四个实际元素，新 int 值初始化为 0。
    // resize 可能重新分配，不能无条件沿用此前保存的元素迭代器。
    result.resize(4);
    // at 保证边界检查；下标 3 在 resize 之后才属于有效范围。
    assert(result.at(3) == 0);
    std::cout << "input size: " << input.size() << '\n';
    for (int value : result)
        std::cout << value << ' ';
    std::cout << '\n';
}
