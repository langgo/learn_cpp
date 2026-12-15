#include <iostream>
#include <deque>

int main() {
    std::deque<int> values{2, 3};
    int &saved = values.front();
    values.push_front(1);
    values.push_back(4); // 两端插入后不复用旧迭代器，元素引用仍有效。
    std::cout << saved << " " << values[2] << " " << values.size() << "\n";
    values.pop_front();
    for (int value : values)
        std::cout << value << " ";
    std::cout << "\n";
}
