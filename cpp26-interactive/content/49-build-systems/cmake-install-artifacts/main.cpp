#include <iostream>
#include <sstream>

int main() {
    // 网页示例直接提供配置内容。配套工程从安装目录读取文件。
    const char *contents = "7";
    std::istringstream config{contents};
    int quota{};
    if (!(config >> quota)) {
        std::cerr << "invalid quota\n";
        return 2;
    }
    std::cout << quota << '\n';
}
