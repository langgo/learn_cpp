#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

struct Sum {
    int value = 0;
    void operator()(int item) {
        value += item;
    }
};

int main() {
    const std::vector<int> values{1, 2, 3};
    Sum sum;
    // 按值传入函数对象，返回的 fun 保存本次调用更新后的副本。
    const auto result = std::ranges::for_each(values, sum);
    std::cout << "original " << sum.value << " result.fun " << result.fun.value
              << " end " << std::boolalpha << (result.in == values.end()) << '\n';
}
