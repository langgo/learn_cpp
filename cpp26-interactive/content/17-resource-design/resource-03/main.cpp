#include <iostream>
#include <memory>
#include <cstdio>

void close_file(std::FILE *file) noexcept {
    const int result = std::fclose(file);
    std::cout << (result == 0 ? "closed\n" : "close failed\n");
}

int main() {
    {
        // FILE必须用正确关闭函数释放，不能用delete。
        std::unique_ptr<std::FILE, decltype(&close_file)> file{std::tmpfile(),
                                                               &close_file};
        if (!file) {
            std::cout << "open failed\n";
            return 0;
        }
        if (std::fputs("owned\n", file.get()) == EOF ||
            std::fseek(file.get(), 0, SEEK_SET) != 0) {
            std::cout << "io failed\n";
            return 0;
        }
        char buffer[16]{};
        if (std::fgets(buffer, sizeof(buffer), file.get()))
            std::cout << buffer;
        else
            std::cout << "read failed\n";
    }
}
