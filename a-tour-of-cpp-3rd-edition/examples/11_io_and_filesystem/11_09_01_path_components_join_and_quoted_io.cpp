// 对应《A Tour of C++》第三版 §11.9.1；原书第 150—153 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>
import std;

int main(int argc, char* argv[])
{
    namespace fs = std::filesystem;
    fs::path path{"dir"};
    path /= "hypothetical.cpp";
    fs::path appended = path;
    appended += ".bak";
    assert(path.stem() == "hypothetical" && appended.extension() == ".bak");
    std::cout << "joined: " << path.generic_string() << '\n';
    std::cout << "appended: " << appended.generic_string() << '\n';
    std::cout << "filename/stem/extension: " << path.filename().generic_string() << '/'
              << path.stem().generic_string() << '/' << path.extension().generic_string() << '\n';
    // 路径按组件迭代，不是逐字符迭代；转换为字符串时受平台编码影响。
    for (const auto& component : path) std::cout << "component: " << component.generic_string() << '\n';
    const fs::path spaced{"dir/file name.cpp"};
    std::ostringstream encoded;
    encoded << spaced;
    std::istringstream decoded{encoded.str()};
    fs::path restored;
    if (!(decoded >> restored)) return 1;
    assert(restored == spaced);
    std::cout << "quoted path: " << encoded.str() << '\n';
    // C++20 起可用 UTF-8 char8_t 源构造 path，但不能据此确定 native() 的字符编码。
    const fs::path utf8{u8"dir/lesson.cpp"};
    assert(utf8.filename() == "lesson.cpp");
    if (argc > 1) {
        const fs::path argument{argv[1]};
        std::error_code error;
        const bool present = fs::exists(argument, error);
        if (error) return 2;
        std::cout << "argument exists: " << std::boolalpha << present << '\n';
    }
}
