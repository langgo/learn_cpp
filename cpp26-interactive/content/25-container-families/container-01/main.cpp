#include <iostream>
#include <vector>

int main() {
    std::vector<int> values;
    values.reserve(100);
    const auto reserved = values.capacity();
    std::cout << values.size() << " " << std::boolalpha << (reserved >= 100) << "\n";

    // resize 创建实际元素，此后才可以用这些下标。
    values.resize(3);
    values[2] = 7;
    std::cout << values.size() << " " << values[0] << " " << values[2] << "\n";

    // 缩小元素数量会删除尾部元素，保留已分配的容量。
    values.resize(1);
    std::cout << values.size() << " " << (values.capacity() == reserved) << "\n";
}
