// 对应《A Tour of C++》第三版 §7.3.3.2，书第 97 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：用 Lambda 初始化。
#include <cassert>
import std;

enum class InitMode { zero, sequence, copy, pattern };

std::vector<int> initialize(InitMode mode, int count, const std::vector<int>& source)
{
    if (count < 0) throw std::invalid_argument{"negative count"};
    // 分支用于产生初值；所有选项都返回同一个类型。
    const std::vector<int> result = [&] {
        switch (mode) {
        case InitMode::zero: return std::vector<int>(static_cast<std::size_t>(count));
        case InitMode::sequence: return std::vector<int>(source.begin(), source.end());
        case InitMode::copy: return source;
        case InitMode::pattern: {
            std::vector<int> values(static_cast<std::size_t>(count));
            for (std::size_t i = 0; i < values.size(); ++i)
                values[i] = static_cast<int>(i % 2);
            return values;
        }
        }
        throw std::invalid_argument{"unknown mode"};
    }();
    return result;
}

int main()
{
    const std::vector<int> source{7, 8};
    const auto zeros = initialize(InitMode::zero, 3, source);
    const auto sequence = initialize(InitMode::sequence, 0, source);
    const auto copy = initialize(InitMode::copy, 0, source);
    const auto pattern = initialize(InitMode::pattern, 4, source);
    assert(std::all_of(zeros.begin(), zeros.end(), [](int value) { return value == 0; }));
    assert(sequence == source && copy == source);
    assert((pattern == std::vector<int>{0, 1, 0, 1}));
    std::cout << "zero=" << zeros.size() << " sequence=" << sequence.size() << " copy=" << copy.size() << '\n';
    std::cout << "pattern:";
    for (int value : pattern) std::cout << ' ' << value;
    std::cout << '\n';
}
