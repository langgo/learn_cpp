// 对应《A Tour of C++》第三版 §9.3.2；原书第 122—123 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::vector<int> traditional{3, 1, 2};
    std::vector<int> ranged = traditional;
    // 传统算法接受迭代器对，ranges 算法也接受整个范围。
    std::sort(traditional.begin(), traditional.end());
    std::ranges::sort(ranged);
    {
        using std::ranges::sort;
        sort(ranged);
    }
    assert(traditional == ranged);
    std::cout << "traditional == ranges: " << std::boolalpha << (traditional == ranged) << '\n';
}
