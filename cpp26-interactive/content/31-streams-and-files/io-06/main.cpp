#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>

struct FileCleanup {
    const char *path;
    bool active = true;
    explicit FileCleanup(const char *value) : path(value) {
    }
    FileCleanup(const FileCleanup &) = delete;
    FileCleanup &operator=(const FileCleanup &) = delete;
    ~FileCleanup() {
        if (active)
            std::remove(path);
    }
    bool finish() {
        if (std::remove(path) != 0)
            return false;
        active = false;
        return true;
    }
};

int main() {
    char path[] = "/tmp/cpp26-library-io-06-XXXXXX";
    // POSIX 创建独立文件并更新 path，再把文件交给 C++ 文件流。
    int descriptor = ::mkstemp(path);
    if (descriptor == -1) {
        std::cerr << "temporary file failed\n";
        return 1;
    }
    FileCleanup cleanup{path};
    if (::close(descriptor) != 0) {
        std::cerr << "close temporary file failed\n";
        return 1;
    }
    {
        std::ofstream output(path, std::ios::trunc);
        if (!output) {
            std::cerr << "open failed\n";
            return 1;
        }
        output << "Ada 42\n";
        output.close(); // 显式关闭以检查最终写入/关闭失败。
        if (!output) {
            std::cerr << "write failed\n";
            return 1;
        }
    }
    std::string line;
    {
        std::ifstream input(path);
        if (!input || !std::getline(input, line)) {
            std::cerr << "read failed\n";
            return 1;
        }
    }
    if (line != "Ada 42") {
        std::cerr << "unexpected content\n";
        return 1;
    }
    if (!cleanup.finish()) {
        std::cerr << "remove failed\n";
        return 1;
    }
    std::cout << line << "\nfile removed\n";
}
