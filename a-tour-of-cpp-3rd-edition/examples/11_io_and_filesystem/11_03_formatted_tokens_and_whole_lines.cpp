// 对应《A Tour of C++》第三版 §11.3；原书第 139—141 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::istringstream numbers{" 1234\n12.34e5"};
    int integer = 0;
    double real = 0;
    if (!(numbers >> integer >> real)) return 1;
    assert(integer == 1234 && real > 1000000 && real < 2000000);
    std::cout << "numbers: " << integer << ' ' << real << '\n';
    std::istringstream token_input{"Eric Bloodaxe\n"};
    std::string token;
    if (!(token_input >> token)) return 1;
    std::cout << "Hello, " << token << "!\n";
    std::istringstream line_input{"Eric Bloodaxe\n"};
    std::string line;
    if (!std::getline(line_input, line)) return 1;
    std::cout << "Hello, " << line << "!\n";
    std::istringstream mixed{"7\nnext line\n"};
    int count = 0;
    if (!(mixed >> count)) return 1;
    // 提取数字后，换行仍在流中；先显式丢弃当前行的剩余内容。
    mixed.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (!std::getline(mixed, line)) return 1;
    assert(count == 7 && line == "next line");
    std::cout << "after number: " << line << '\n';
    std::istringstream large{std::string(4096, ';')};
    if (!(large >> token)) return 1;
    assert(token.size() == 4096);
    std::cout << "grown string length: " << token.size() << '\n';
}
