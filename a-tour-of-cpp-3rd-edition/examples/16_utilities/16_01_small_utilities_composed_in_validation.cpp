// 对应《A Tour of C++》第 3 版 §16.1（Introduction）；书页 213。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;
int main()
{
    auto limit = std::make_pair(std::chrono::seconds{2}, std::chrono::seconds{5});
    std::function<bool(std::chrono::seconds)> accepts = [limit](auto duration) {
        return limit.first <= duration && duration <= limit.second;
    }; // 小组件可以组合起来，完成应用所需的判定。
    assert(accepts(std::chrono::seconds{3}) && !accepts(std::chrono::seconds{8}));
    std::cout << "3s=" << accepts(std::chrono::seconds{3})
              << " 8s=" << accepts(std::chrono::seconds{8}) << '\n';
}
