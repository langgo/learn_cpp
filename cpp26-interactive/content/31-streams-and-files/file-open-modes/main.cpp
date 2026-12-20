#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unistd.h>

struct FileCleanup {
    const char *path;
    explicit FileCleanup(const char *value) : path(value) {
    }
    FileCleanup(const FileCleanup &) = delete;
    FileCleanup &operator=(const FileCleanup &) = delete;
    ~FileCleanup() {
        if (path) {
            std::remove(path);
        }
    }
};

void seed(const char *path) {
    std::ofstream output(path);
    output.exceptions(std::ios::failbit | std::ios::badbit);
    output << "ABC";
    output.close();
}

std::string run_case(const char *path, std::ios::openmode mode) {
    seed(path);
    {
        std::fstream file(path, mode);
        file.exceptions(std::ios::failbit | std::ios::badbit);
        file.seekp(0);
        file << 'X';
        file.close();
    }
    std::ifstream input(path);
    input.exceptions(std::ios::failbit | std::ios::badbit);
    std::string text;
    std::getline(input, text);
    return text;
}

int main() {
    char path[] = "/tmp/cpp26-open-modes-XXXXXX";
    int descriptor = ::mkstemp(path);
    if (descriptor == -1) {
        return 1;
    }
    FileCleanup cleanup{path};
    if (::close(descriptor) != 0) {
        return 1;
    }
    try {
        // 每轮都先恢复 ABC，然后用相同的 seekp(0) 和写入动作比较模式。
        std::cout << "out: " << run_case(path, std::ios::out) << '\n';
        std::cout << "app: " << run_case(path, std::ios::out | std::ios::app) << '\n';
        std::cout << "ate: "
                  << run_case(path, std::ios::in | std::ios::out | std::ios::ate)
                  << '\n';
        if (std::remove(path) != 0) {
            throw std::runtime_error("remove failed");
        }
        cleanup.path = nullptr;
    } catch (const std::exception &) {
        std::cerr << "file operation failed\n";
        return 1;
    }
}
