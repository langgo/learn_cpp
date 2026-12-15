#include <filesystem>
#include <iostream>
#include <string>
#include <system_error>
#include <unistd.h>

int main() {
    namespace fs = std::filesystem;
    std::error_code error;
    fs::path temporary = fs::temp_directory_path(error);
    if (error) {
        return 1;
    }
    fs::path root = temporary / ("cpp26-fs-" + std::to_string(::getpid()));
    std::error_code cleanup_error;
    fs::remove_all(root, cleanup_error);

    // 查询和真正操作分别检查结果；exists 不替代 create_directory 的错误处理。
    bool exists = fs::exists(root, error);
    std::cout << std::boolalpha << "missing " << exists << ' ' << bool(error) << '\n';
    error.clear();
    bool created = fs::create_directory(root, error);
    std::cout << "create " << created << ' ' << bool(error) << '\n';
    error.clear();
    bool created_again = fs::create_directory(root, error);
    std::cout << "again " << created_again << ' ' << bool(error) << '\n';
    error.clear();
    bool removed = fs::remove(root, error);
    std::cout << "remove " << removed << ' ' << bool(error) << '\n';
}
