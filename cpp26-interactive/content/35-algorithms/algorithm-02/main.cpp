#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

int main() {
    std::vector<int> source{1, 2, 3};
    std::vector<int> appended;
    appended.reserve(3); // reserve 没有让 begin 成为可写元素。
    std::copy(source.begin(), source.end(), std::back_inserter(appended));
    std::vector<int> assigned(source.size());
    std::copy(source.begin(), source.end(), assigned.begin()); // 目标已有足够元素。
    std::cout << appended.size() << " " << assigned.size() << "\n";
    for (int value : assigned)
        std::cout << value << " ";
    std::cout << "\n";
}
