#include <iostream>
#include <vector>
#include <numeric>

int main() {
    std::vector<int> values{1, 2, 3, 4};
    auto ordered = std::accumulate(values.begin(), values.end(), 0LL);
    // 小整数加法允许分组，范围内的各组总和相同。
    auto grouped = std::reduce(values.begin(), values.end(), 0LL);
    auto difference = std::accumulate(values.begin(), values.end(), 0LL,
                                      [](long long result, int value) {
                                          return result - value;
                                      });
    std::cout << ordered << " " << grouped << " " << difference << "\n";
}
