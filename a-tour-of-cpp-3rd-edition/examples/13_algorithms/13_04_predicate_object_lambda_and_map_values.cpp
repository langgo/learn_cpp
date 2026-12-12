// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.4，原书第 181—181 页。
#include <cassert>
import std;

struct GreaterThan {
    int threshold;
    bool operator()(const std::pair<const std::string, int>& entry) const
    {
        // 参数匹配 map 的实际 value_type，避免复制键字符串。
        return entry.second > threshold;
    }
};

int main()
{
    const std::map<std::string, int> values{{"alpha", 10}, {"beta", 50}, {"gamma", 100}};
    const auto object_result = std::ranges::find_if(values, GreaterThan{42});
    const int threshold = 42;
    const auto lambda_result = std::ranges::find_if(values, [threshold](const auto& entry) {
        return entry.second > threshold;
    });
    assert(object_result != values.end() && object_result == lambda_result);
    std::cout << object_result->first << ": " << object_result->second << '\n';
    assert(std::ranges::find_if(values, GreaterThan{200}) == values.end());
    std::cout << "missing threshold found=false\n";
}
