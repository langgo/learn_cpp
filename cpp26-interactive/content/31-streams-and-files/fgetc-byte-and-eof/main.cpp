#include <cstdio>

int main() {
    std::FILE *file = std::tmpfile();
    if (!file) {
        return 1;
    }
    if (std::fputc(255, file) == EOF || std::fseek(file, 0, SEEK_SET) != 0) {
        std::fclose(file);
        return 1;
    }

    // 先以 int 保存字节值或 EOF，区分后再转换。
    const int byte = std::fgetc(file);
    const int next = std::fgetc(file);
    const bool read_failed = std::ferror(file) != 0;
    const int close_status = std::fclose(file);
    if (byte == EOF || read_failed || close_status == EOF) {
        return 1;
    }
    std::printf("%u %d\n", static_cast<unsigned>(static_cast<unsigned char>(byte)),
                next == EOF);
}
