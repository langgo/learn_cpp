/*
文件：examples/11_io_and_filesystem/11_09_01_path_components_join_and_quoted_io.cpp
示例：连接路径、追加后缀并读回带空格路径
作用：拼接文件路径，再追加 .bak，拆分组件，并验证带空格路径的读回和可选参数查询。
知识点：
  - /= 添加路径组件，+= 直接追加字符，两者结果不同。
  - 路径按组件遍历；stem 和 extension 从文件名文本中拆分。
  - 路径流输出会加引号和转义，使带空格的路径能完整读回。
  - 路径编码依赖平台；exists 返回 false 时，还要看 error_code 才知道是否查询失败。
背景与标准：
  对应《A Tour of C++》第三版 §11.9.1；原书第 150—153 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main(int argc, char* argv[])
{
    namespace fs = std::filesystem;
    fs::path path{"dir"};
    path /= "hypothetical.cpp";
    fs::path appended = path;

    // += 直接追加 .bak，得到 hypothetical.cpp.bak；最后一个扩展名是 .bak。
    appended += ".bak";

    assert(path.stem() == "hypothetical" && appended.extension() == ".bak");

    std::cout << "joined: " << path.generic_string() << '\n';
    std::cout << "appended: " << appended.generic_string() << '\n';
    std::cout << "filename/stem/extension: " << path.filename().generic_string() << '/'
              << path.stem().generic_string() << '/' << path.extension().generic_string() << '\n';

    // 遍历时分别得到目录名和文件名，不是一个个字符；转成 string 时还要按平台编码处理。
    for (const auto& component : path) std::cout << "component: " << component.generic_string() << '\n';

    const fs::path spaced{"dir/file name.cpp"};
    std::ostringstream encoded;

    // 输出路径时会加引号和转义，读回时文件名里的空格不会把路径截断。
    encoded << spaced;

    std::istringstream decoded{encoded.str()};
    fs::path restored;
    if (!(decoded >> restored)) return 1;

    assert(restored == spaced);

    std::cout << "quoted path: " << encoded.str() << '\n';

    // C++20 起可以从 char8_t 的 UTF-8 文本创建 path；native() 用什么编码仍取决于平台。
    const fs::path utf8{u8"dir/lesson.cpp"};

    assert(utf8.filename() == "lesson.cpp");

    if (argc > 1) {
        const fs::path argument{argv[1]};
        std::error_code error;
        const bool present = fs::exists(argument, error);

        // 先看 error；查询出错要处理错误，查询成功但返回 false 通常表示路径不存在。
        if (error) return 2;
        std::cout << "argument exists: " << std::boolalpha << present << '\n';
    }
}
