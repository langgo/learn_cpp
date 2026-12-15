#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

struct Record {
    int id;
    char tag;
};

int main() {
    const std::vector<Record> pending{{7, 'A'}, {7, 'B'}, {9, 'C'}};
    const std::vector<Record> cancelled{{7, 'X'}, {8, 'Y'}};
    std::vector<Record> left;
    // 只比较编号，输出仍是第一段的完整记录。
    std::ranges::set_difference(pending, cancelled, std::back_inserter(left), {},
                                &Record::id, &Record::id);
    for (const auto &item : left) {
        std::cout << item.id << ' ' << item.tag << '\n';
    }
}
