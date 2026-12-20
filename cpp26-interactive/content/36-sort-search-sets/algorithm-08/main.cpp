#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

struct Record {
    int group;
    std::string name;
};

int main() {
    std::vector<Record> records{{2, "A"}, {1, "B"}, {2, "C"}, {1, "D"}};
    std::stable_sort(
        records.begin(), records.end(), [](const Record &left, const Record &right) {
            return left.group < right.group; // 相同 group 两方向都为 false。
        });
    for (const auto &record : records)
        std::cout << record.group << ":" << record.name << " ";
    std::cout << "\n";
}
