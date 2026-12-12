// 对应《A Tour of C++》第三版 §3.5；书内第 42 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

namespace scores {
struct Summary { std::string label; int total; };
Summary summarize(const std::vector<int>& values) {
    int total = 0;
    for (int value : values) total += value;
    return {"exam", total}; // 返回有名称的结果类型，避免输出形参和含糊的字段名。
}
}

int main() {
    using scores::summarize; // 只引入所需名称，不污染公共接口。
    const std::vector<int> values{18, 24};
    const scores::Summary summary = summarize(values);
    assert(summary.total == 42);
    std::cout << summary.label << " total=" << summary.total << '\n';
}
