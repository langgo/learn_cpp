#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

int main() {
    std::vector<int> source{2, 3};
    std::vector<int> doubled;
    std::transform(source.begin(), source.end(), std::back_inserter(doubled),
                   [](int value) {
                       return value * 2;
                   });
    source[0] = 5;
    // doubled 已经拥有计算出的值，之后修改 source 不会改变它。
    std::cout << doubled[0] << " " << doubled[1] << " " << source[0] << "\n";
}
