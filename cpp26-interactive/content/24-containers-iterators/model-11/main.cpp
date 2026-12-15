#include <iostream>
#include <memory>
#include <vector>

void print_values(const std::vector<int> &values) {
    std::cout << values.size() << ":";
    for (int value : values)
        std::cout << " " << value;
    std::cout << "\n";
}

int main() {
    // 圆括号的两个参数是数量与初值。
    std::vector<int> repeated(3, 7);
    // 花括号优先匹配元素列表构造。
    std::vector<int> explicit_values{3, 7};
    print_values(repeated);
    print_values(explicit_values);

    // 外层向量保存两份独立的行。
    std::vector<std::vector<int>> rows(2, std::vector<int>(3, 7));
    rows[0].push_back(9);
    for (const auto &row : rows)
        print_values(row);

    std::vector<std::unique_ptr<int>> handles(2);
    std::cout << "default handles: " << handles.size() << ' '
              << (handles.front() == nullptr) << ' ' << (handles.back() == nullptr)
              << '\n';
}
