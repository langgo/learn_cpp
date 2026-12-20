#include <iostream>
#include <array>
#include <fstream>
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
    char path[] = "/tmp/cpp26-library-io-07-XXXXXX";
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
    // 文件格式由明确的字节序列定义，不直接写含指针或填充的任意对象。
    const std::array<char, 4> bytes{'A', '\0', 'B', '\n'};
    {
        std::ofstream output(path, std::ios::binary | std::ios::trunc);
        if (!output) {
            std::cerr << "open failed\n";
            return 1;
        }
        output.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        output.close();
        if (!output) {
            std::cerr << "write failed\n";
            return 1;
        }
    }
    std::array<char, 4> loaded{};
    {
        std::ifstream input(path, std::ios::binary);
        if (!input ||
            !input.read(loaded.data(), static_cast<std::streamsize>(loaded.size()))) {
            std::cerr << "read failed\n";
            return 1;
        }
        if (input.gcount() != 4 || loaded != bytes) {
            std::cerr << "content failed\n";
            return 1;
        }
    }
    if (!cleanup.finish()) {
        std::cerr << "remove failed\n";
        return 1;
    }
    std::cout << loaded.size() << " " << std::boolalpha << (loaded[1] == '\0') << " "
              << loaded[2] << "\n";
}
