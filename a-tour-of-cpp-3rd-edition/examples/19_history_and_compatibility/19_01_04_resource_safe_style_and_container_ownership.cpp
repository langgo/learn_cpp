// 对应《A Tour of C++》第 3 版 §19.1.4（Standards and Style）；原书第 261 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // 标准允许裸 new；推荐风格让容器和所有权句柄承担释放责任。
    std::vector<int> values{1, 2, 3}; // 直接由容器管理元素，无需额外智能指针。
    values.push_back(4);
    const auto copy = values;
    assert(copy.size() == 4 && copy.back() == 4);
    std::cout << "owned_values=" << values.size() << " copied_values=" << copy.size() << '\n';
}
