#include <cstddef>
#include <iostream>
#include <iterator>
#include <vector>

namespace app {
struct Batch {
    int values[3];
};

std::size_t size(const Batch &batch) {
    return std::size(batch.values);
}
}

template <class T> auto count_items(const T &value) {
    using std::size;
    // 标准后备来自普通查找，app::size 来自 ADL。
    return size(value);
}

int main() {
    const app::Batch batch{{1, 2, 3}};
    const std::vector<int> values{4, 5};
    std::cout << count_items(batch) << ' ' << count_items(values) << '\n';
    const int raw[3]{6, 7, 8};
    // 数组重载从数组引用的类型中取得 N，不依赖 size 成员。
    std::cout << std::size(raw) << '\n';
}
