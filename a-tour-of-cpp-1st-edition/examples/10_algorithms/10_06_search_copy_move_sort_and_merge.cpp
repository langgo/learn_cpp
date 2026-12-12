// 最低标准：C++11
// 对应《A Tour of C++》§10.6，原书第 114—115 页。
// 对半开序列执行查找、计数、替换、复制、移动、排序与归并。
#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>

// 统一迭代接口可用于不同容器；只读引用不复制全部元素。
template<typename Container>
void print_values(const char* label, const Container& values)
{
    std::cout << label;
    for (const auto& value : values)
        std::cout << value << ' ';
    std::cout << '\n';
}

int main()
{
    std::vector<int> values{3, 1, 2, 2};
    // find 使用 ==，find_if 使用一元谓词；二者只返回首匹配，不收集所有位置。
    const auto found = std::find(values.begin(), values.end(), 2);
    const auto found_if = std::find_if(values.begin(), values.end(),
                                     [](int value) { return value > 2; });
    // 搜索失败返回输入末尾；解引用前的检查是访问位置的前提。
    assert(found != values.end() && found_if != values.end());
    std::cout << "find: " << *found << ", find_if: " << *found_if << '\n';
    // count_if 对每个元素调用一次一元谓词；不要照原书表格笔误额外传入比较值。
    std::cout << "count: " << std::count(values.begin(), values.end(), 2)
              << ", count_if: " << std::count_if(values.begin(), values.end(),
                    [](int value) { return value % 2 == 0; }) << '\n';
    // replace 系列修改元素值，不改变 vector 的大小或结构，也不替容器增删元素。
    std::replace(values.begin(), values.end(), 1, 4);
    std::replace_if(values.begin(), values.end(),
                    [](int value) { return value > 2; }, 9);
    print_values("replaced: ", values);

    // 普通输出迭代器需要足够的已构造元素；reserve 只有容量，不能替代这里的尺寸构造。
    std::vector<int> copied(values.size());
    const auto copy_end = std::copy(values.begin(), values.end(), copied.begin());
    // copy 返回最后写入位置之后的迭代器，这里恰好填满目标。
    assert(copy_end == copied.end());
    if (copy_end != copied.end()) return 1;
    // 目标数量未知且初始为空，back_inserter 请求 push_back，免去估算输出空间。
    std::vector<int> selected;
    std::copy_if(values.begin(), values.end(), std::back_inserter(selected),
                 [](int value) { return value == 2; });
    print_values("copy: ", copied);
    print_values("copy_if: ", selected);

    // 三参数 move 是算法；unique_ptr 移动后明确保证源指针为空。
    std::vector<std::unique_ptr<int>> owners;
    owners.push_back(std::unique_ptr<int>{new int{7}});
    std::vector<std::unique_ptr<int>> moved(1);
    // 三参数 move 逐元素转移所有权，源 vector 仍有一个元素，只是该 unique_ptr 变空。
    // 单参数 std::move 是表达式类别转换；一般类型的移动后状态不能统一断言为空。
    const auto move_end = std::move(owners.begin(), owners.end(), moved.begin());
    assert(!owners[0] && moved[0] && move_end == moved.end());
    if (owners[0] || !moved[0] || move_end != moved.end()) return 1;
    std::cout << "moved value: " << *moved[0] << ", source null: true\n";

    // sort 需要随机访问和严格弱序；先按 < 排序，把相等 int 放到相邻位置。
    std::sort(copied.begin(), copied.end());
    std::vector<int> unique;
    // unique_copy 用 == 跳过相邻重复值，源 copied 中的重复元素仍在，size 也不变。
    std::unique_copy(copied.begin(), copied.end(), std::back_inserter(unique));
    print_values("sorted: ", copied);
    print_values("unique_copy: ", unique);
    // equal_range 返回按比较关系等价的 [first, second)。
    // 判定为 !(x < 2) && !(2 < x)。
    // 它不调用 ==；整数在此两种关系一致，用户类型可能像 Entry 那样存在区别。
    // 查找使用的比较关系必须与准备此范围的排序关系协调。
    const auto equal = std::equal_range(copied.begin(), copied.end(), 2);
    assert(std::distance(equal.first, equal.second) == 2);
    std::cout << "equal_range count: " << std::distance(equal.first, equal.second)
              << '\n';
    // greater 给出严格的降序比较；排序后若再二分查找，也应改用相同的比较关系。
    std::sort(copied.begin(), copied.end(), std::greater<int>{});
    print_values("descending: ", copied);

    // 这两个新输入各自已按 < 排序，merge 可线性归并；不会替未排序输入先排序。
    const std::vector<int> left{1, 3};
    const std::vector<int> right{2, 4};
    std::vector<int> merged;
    // 输入与输出容器独立，不依赖重叠写入；输出插入迭代器负责扩展目标。
    std::merge(left.begin(), left.end(), right.begin(), right.end(),
               std::back_inserter(merged));
    assert((merged == std::vector<int>{1, 2, 3, 4}));
    print_values("merge: ", merged);
}
