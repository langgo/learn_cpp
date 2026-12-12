// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.7，原书第 183—184 页。
#include <cassert>
import std;

int main()
{
    const std::vector<int> values{1, 2, 3, 4};
    std::vector<int> selected;
    std::ranges::copy_if(values, std::back_inserter(selected), [](int value) {
        // 谓词只读取值，输出迭代器负责构造新元素。
        return value % 2 == 0;
    });
    const auto missing = std::ranges::find(values, 9);
    assert(missing == values.end() && selected == std::vector<int>({2, 4}));
    std::cout << selected[0] << ' ' << selected[1] << '\n';
    std::cout << "not found=" << std::boolalpha << (missing == values.end()) << '\n';
}
