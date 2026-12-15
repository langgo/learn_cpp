#include <fstream>
#include <iostream>

#if defined(__cpp_lib_fstream_native_handle) && defined(__linux__)
#include <sys/stat.h>

bool is_character_device(const std::ifstream &input) {
    // 流可以已经读失败，仍须以文件的打开状态为准。
    if (!input.is_open())
        return false;
    struct stat info{};
    return ::fstat(input.native_handle(), &info) == 0 && S_ISCHR(info.st_mode);
}
#endif

int main() {
#if defined(__cpp_lib_fstream_native_handle) && defined(__linux__)
    const bool read_first = true;
    std::ifstream input("/dev/null");
    if (!input.is_open())
        return 1;
    int value{};
    if (read_first)
        input >> value;
    std::cout << static_cast<bool>(input) << ' ' << input.is_open() << ' '
              << is_character_device(input) << '\n';
#else
    std::cout << "native file handle unavailable: standard branch not executed\n";
#endif
}
