#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

int main() {
    namespace fs = std::filesystem;
    const fs::path path{"demo/site/current/../config.txt"};
    // 先由文件系统解析原路径，再对照单纯按组件整理的路径。
    std::ifstream direct(path);
    std::ifstream normalized(path.lexically_normal());
    std::string first;
    std::string second;
    if (!(direct >> first) || !(normalized >> second)) {
        return 1;
    }
    std::cout << first << ' ' << second << '\n';
    std::cout << fs::canonical(path).parent_path().filename().string() << '\n';
}
