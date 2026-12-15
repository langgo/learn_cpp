#include <iostream>
#include <vector>

int main() {
    std::vector<int> values{1, 2, 3, 4};
    // 循环头不递增，由两个分支各自决定下一位置。
    for (auto it = values.begin(); it != values.end();) {
        // 删除会使原位置失效；保存返回的新位置，可能正好是终点。
        if (*it % 2 == 0)
            it = values.erase(it);
        // 仅在保留元素时递增；删除后再递增会跳过下一待处理元素。
        else
            ++it;
    }
    for (int value : values)
        std::cout << value << " ";
    std::cout << "\n";
}
