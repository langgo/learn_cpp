#include <iostream>
#include <filesystem>

int main() {
    std::filesystem::path path{"folder"};
    // 这里只组合路径值，不创建目录或文件。
    path /= "drafts/../lesson.cpp";
    auto normalized = path.lexically_normal();
    // 通用字符串格式使用斜杠，便于核对词法结果。
    std::cout << normalized.generic_string() << "\n";
    std::cout << normalized.filename().string() << " "
              << normalized.extension().string() << "\n";
}
