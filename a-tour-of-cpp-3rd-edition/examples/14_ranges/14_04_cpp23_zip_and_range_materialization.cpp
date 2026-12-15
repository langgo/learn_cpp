/*
文件：examples/14_ranges/14_04_cpp23_zip_and_range_materialization.cpp
示例：配对不同长度范围并物化计算结果
作用：把三个姓名和两个号码配成两对。再把号码加一并存进新 vector，修改原号码后检查新结果不变。
知识点：
  - zip 访问原元素，任一输入到末尾就结束，所以这里只有两对。
  - ranges::to 把计算结果存进新容器，新容器负责保存和释放自己的元素。
  - views::all 也能接收临时 vector，用 owning_view 保存它。
  - 已经复制到 selected 的整数，不再随着 numbers 的修改而改变。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23。
  对应《A Tour of C++》第三版 §14.4，原书第 188—190 页。
*/

#include <cassert>

import std;

int main()
{
    std::vector<std::string> names{"alpha", "beta", "gamma"};
    std::vector<int> numbers{10, 20};
    auto paired = std::views::zip(names, numbers);

    // numbers 只有两项，zip 就只生成两对；gamma 没有配对号码，不会输出。
    assert(paired.size() == 2);

    // 这里的 name 和 number 引用原来的姓名和号码；auto 绑定没有把它们复制成独立数据。
    for (auto [name, number] : paired)
        std::cout << name << ": " << number << '\n';

    auto selected = numbers | std::views::transform([](int value) { return value + 1; })
                            | std::ranges::to<std::vector>();

    // selected 已经存好另一份整数；再改 numbers 不会改变 selected。
    numbers[0] = 99;

    assert(selected == std::vector<int>({11, 21}));

    std::cout << "owned:";
    for (int value : selected) std::cout << ' ' << value;
    std::cout << '\n';

    // 临时 vector 被移进 owned，由 owned 负责保存和释放；这行结束后元素仍然存在。
    auto owned = std::views::all(std::vector<int>{1, 2, 3});

    static_assert(std::ranges::view<decltype(owned)>);

    std::cout << "owning view size=" << owned.size() << '\n';
}
