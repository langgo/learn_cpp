// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5.2，原书第 192—193 页。
#include <cassert>
import std;

struct Sentinel {
    const char* physical_end{};
    char stop{};
    friend bool operator==(const char* position, Sentinel sentinel)
    {
        // 先检查物理边界，只有仍在范围内才读取字符。
        return position == sentinel.physical_end || *position == sentinel.stop;
    }
};
static_assert(std::sentinel_for<Sentinel, const char*>);
static_assert(!std::sized_sentinel_for<Sentinel, const char*>);
static_assert(std::contiguous_iterator<const char*>);
static_assert(std::output_iterator<int*, int>);

int main()
{
    const char message[]{"Hello, World!\nBye for now\n"};
    const char* first = message;
    const char* last = message + sizeof(message) - 1;
    std::string output;
    std::ranges::copy(first, Sentinel{last, '\n'}, std::back_inserter(output));
    assert(output == "Hello, World!");
    std::cout << output << '\n';
    const char no_delimiter[]{"bounded"};
    const char* start = no_delimiter;
    const char* finish = no_delimiter + sizeof(no_delimiter) - 1;
    std::string bounded;
    std::ranges::copy(start, Sentinel{finish, '\n'}, std::back_inserter(bounded));
    assert(bounded == "bounded");
    std::cout << bounded << '\n';
}
