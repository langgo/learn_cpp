#include <future>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::vector<int> input{1, 2, 3};
    // 输入所有权移入任务，future 再把独立结果移回调用线程。
    auto result = std::async(
        std::launch::async,
        [](std::vector<int> values) {
            for (int &value : values) {
                value *= 2;
            }
            return values;
        },
        std::move(input));
    auto output = result.get();
    std::cout << "input " << input.size() << " output";
    for (int value : output) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
}
