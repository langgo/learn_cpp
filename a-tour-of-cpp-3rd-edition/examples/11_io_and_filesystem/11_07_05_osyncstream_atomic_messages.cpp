// 对应《A Tour of C++》第三版 §11.7.5；原书第 149—149 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::ostringstream target;
    const auto write_message = [&target](int number) {
        // 同一底层缓冲区的所有写入都经过 osyncstream，按消息协调提交。
        std::osyncstream output{target};
        output << "worker " << number << ": complete\n";
    };
    std::thread first{write_message, 1};
    std::thread second{write_message, 2};
    first.join();
    second.join();
    std::istringstream input{target.str()};
    std::array<std::string, 2> lines;
    if (!std::getline(input, lines[0]) || !std::getline(input, lines[1])) return 1;
    std::string extra;
    const bool extra_read = static_cast<bool>(std::getline(input, extra));
    assert(!extra_read);
    // 这里只检查消息是否完整；线程顺序不确定，展示前先排序。
    std::sort(lines.begin(), lines.end());
    assert(lines[0] == "worker 1: complete" && lines[1] == "worker 2: complete");
    for (const auto& line : lines) std::cout << line << '\n';
    std::cout << "complete synchronized messages: 2\n";
}
