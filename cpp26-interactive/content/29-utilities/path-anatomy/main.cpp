#include <filesystem>
#include <iostream>

int main() {
    namespace fs = std::filesystem;
    fs::path base{"docs"};
    // 路径连接添加组件，字符串追加只在现有文本末尾增加字符。
    fs::path joined = base / "archive.tar.gz";
    fs::path appended = base;
    appended += ".bak";
    std::cout << joined.generic_string() << '\n';
    std::cout << joined.filename().string() << ' ' << joined.stem().string() << ' '
              << joined.extension().string() << '\n';
    std::cout << appended.generic_string() << ' '
              << joined.lexically_relative(base).generic_string() << '\n';
}
