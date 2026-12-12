// 最低标准：C++11
// 对应《A Tour of C++》§10.8，原书第 115—116 页。
// 结合半开子范围、只读谓词和插入迭代器，落实算法使用建议。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <vector>

int main()
{
    const std::vector<int> input{1, 2, 3, 4, 5};
    // 半开子区间 [begin()+1, end()-1) 只包含 2、3、4。
    // 偏移操作依赖 vector 的随机访问迭代器；本例五个元素足以构成此子范围。
    const auto first = input.begin() + 1;
    // last 指向容器中的 5，却是本次输入范围的尾后界限，算法不读取它。
    const auto last = input.end() - 1;
    std::vector<int> even;
    // 只读谓词选择 2 和 4；插入迭代器扩展 even，输入容器并未增加或减少元素。
    std::copy_if(first, last, std::back_inserter(even),
                 [](int value) { return value % 2 == 0; });
    assert((even == std::vector<int>{2, 4}));
    // 未找到标记是传入的 last，不一定为 input.end；不能把这个标记当匹配结果读取。
    assert(std::find(first, last, 5) == last);
    // distance 计算半开输入包含的三项，而非整个容器的五项。
    std::cout << "subrange size: " << std::distance(first, last) << '\n';
    for (int value : even)
        std::cout << value << ' ';
    std::cout << "\n5 in subrange: false\n";
    std::cout << "source size: " << input.size() << ", result size: " << even.size()
              << '\n';
}
