#include <iostream>
#include <utility>

int main() {
    std::pair first{10, 3};
    std::pair second{20, 4};
    // 两个 _ 不参与后续查找；auto& 修改原记录，auto 保存副本。
    auto &[_, amount] = first;
    auto [_, saved] = second;
    amount += saved;
    second.second = 9;
    std::cout << first.second << ' ' << saved << '\n';
}
