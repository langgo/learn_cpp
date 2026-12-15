#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

struct Record {
    std::string text;
    std::size_t start;
    std::size_t length;

    std::string_view field() const & {
        // 从当前对象的文字重建借用。
        return std::string_view{text}.substr(start, length);
    }
    std::string_view field() const && = delete;
};

int main() {
    std::vector<Record> rows;
    {
        const Record parsed{"id=7;zone=A", 3, 1};
        rows.push_back(parsed);
    }
    rows.push_back(Record{"id=9;zone=B", 3, 1});
    rows.reserve(rows.capacity() + 1);

    std::cout << rows[0].field() << ' ' << rows[1].field() << '\n';
}
