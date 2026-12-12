// 对应《A Tour of C++》第 3 版 §19.2.5（C++11 Standard-Library Components）；原书第 265 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    auto owner = std::make_shared<std::array<int, 3>>(std::array<int, 3>{{1, 2, 3}});
    std::weak_ptr<std::array<int, 3>> observer = owner;
    std::unordered_map<int, int> values;
    values.emplace(1, owner->back());
    auto result = std::make_tuple(values.at(1), owner->size());
    assert(std::get<0>(result) == 3 && std::get<1>(result) == 3);
    owner.reset(); // 弱引用不延长对象寿命。
    assert(observer.expired());
    std::cout << "value=" << std::get<0>(result) << " size=" << std::get<1>(result)
              << " expired=" << std::boolalpha << observer.expired() << '\n';
}
