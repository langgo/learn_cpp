#include <iostream>
#include <array>
#include <cstddef>
#include <sstream>
#include <string>
#include <string_view>
#include <charconv>
#include <system_error>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>

struct Record {
    std::string name;
    int score;
};
bool parse_record(std::string_view line, Record &record) {
    auto comma = line.find(',');
    if (comma == std::string_view::npos || comma == 0 || comma > 12)
        return false;
    auto name = line.substr(0, comma);
    constexpr std::string_view letters =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    for (char value : name) {
        if (letters.find(value) == std::string_view::npos)
            return false;
    }
    auto field = line.substr(comma + 1);
    int candidate{};
    auto result = std::from_chars(field.data(), field.data() + field.size(), candidate);
    // 字段结束位置和范围都有效，才更新目标记录。
    if (result.ec != std::errc{} || result.ptr != field.data() + field.size() ||
        candidate < -100 || candidate > 100)
        return false;
    record = Record{std::string(name), candidate};
    return true;
}
bool read_line(std::istream &input, std::string &line) {
    if (!std::getline(input, line))
        return false;
    // 只有读取到换行分隔符时，才把紧邻的回车视作 CRLF 的一部分。
    if (!input.eof() && !line.empty() && line.back() == '\r')
        line.pop_back();
    return true;
}
bool no_extra_input(std::istream &input) {
    input >> std::ws;
    return input.eof() && !input.bad();
}
struct FileCleanup {
    const char *path;
    bool active = true;
    explicit FileCleanup(const char *filename) : path(filename) {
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
    std::array<Record, 8> records{};
    std::string line;
    if (!read_line(std::cin, line)) {
        std::cout << "invalid input\n";
        return 0;
    }
    // 先取第一行，再从这一行提取数量，可以明确区分空白首行。
    std::istringstream header{line};
    long long count{};
    if (!(header >> count) || count < 0 ||
        count > static_cast<long long>(records.size()) || !no_extra_input(header)) {
        std::cout << "invalid input\n";
        return 0;
    }
    const auto size = static_cast<std::size_t>(count);
    for (std::size_t index = 0; index < size; ++index) {
        if (!read_line(std::cin, line) || !parse_record(line, records[index])) {
            std::cout << "invalid input\n";
            return 0;
        }
    }
    if (!no_extra_input(std::cin)) {
        std::cout << "invalid input\n";
        return 0;
    }
    char path[] = "/tmp/cpp26-practice-05-XXXXXX";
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
            std::cerr << "file open failed\n";
            return 1;
        }
        for (std::size_t index = 0; index < size; ++index) {
            const auto &record = records[index];
            output << record.name << ',' << record.score << '\n';
        }
        output.close();
        if (!output) {
            std::cerr << "file write failed\n";
            return 1;
        }
    }
    std::size_t loaded{};
    long long sum{};
    {
        std::ifstream input(path);
        if (!input) {
            std::cerr << "file open failed\n";
            return 1;
        }
        while (read_line(input, line)) {
            Record record{};
            if (!parse_record(line, record)) {
                std::cerr << "file parse failed\n";
                return 1;
            }
            if (loaded == size) {
                std::cerr << "roundtrip failed\n";
                return 1;
            }
            const auto &expected = records[loaded];
            if (record.name != expected.name || record.score != expected.score) {
                std::cerr << "roundtrip failed\n";
                return 1;
            }
            ++loaded;
            sum += record.score;
        }
        if (!input.eof() || input.bad()) {
            std::cerr << "file read failed\n";
            return 1;
        }
    }
    if (loaded != size) {
        std::cerr << "roundtrip failed\n";
        return 1;
    }
    if (!cleanup.finish()) {
        std::cerr << "file remove failed\n";
        return 1;
    }
    std::cout << "records=" << loaded << " sum=" << sum
              << " roundtrip=true file_removed=true\n";
}
