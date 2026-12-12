// 对应《A Tour of C++》第三版 §6.5.3；书内第 84 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

struct Item { int value; };

int main() {
    std::vector<Item> items{{10}, {20}, {30}};
    auto it = items.begin();
    ++it; it += 1; --it; // 随机访问迭代器支持这些导航操作。
    assert(it->value == 20 && (*it).value == 20 && it[1].value == 30);
    const auto distance = (it + 1) - items.begin();
    it -= 1;
    assert(distance == 2 && it->value == 10);
    std::cout << "iterator=" << it->value << ", distance=" << distance << '\n';
    auto owner = std::make_unique<Item>(Item{42});
    auto target = std::move(owner); // unique_ptr 明确保证移动后源为空。
    assert(!owner && target->value == 42 && (*target).value == 42);
    auto array = std::make_unique<int[]>(2);
    array[0] = 7; array[1] = 8;
    std::cout << "owned=" << target->value << ", array=" << array[0] << ',' << array[1] << '\n';
}
