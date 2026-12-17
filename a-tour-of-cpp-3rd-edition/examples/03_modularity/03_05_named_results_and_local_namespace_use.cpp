/*
文件：examples/03_modularity/03_05_named_results_and_local_namespace_use.cpp
示例：命名空间中的记录结果与局部 using
作用：对 18 和 24 求和，返回带标签的 Summary，main 只引入需要的 summarize
名称并打印结果。
知识点：
  - Summary 把标签和总分放进一个返回对象，调用者能按成员名读取。
  - 函数只读输入，返回对象自己保存字符串，不依赖输入容器继续存活。
  - 局部 using 只引入函数名，类型仍用 scores::Summary 写清出处。
背景与标准：
  对应《A Tour of C++》第三版 §3.5；书内第 42 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

namespace scores {
// Summary 自己保存标签和总分，输入容器销毁后结果仍能使用。
struct Summary {
  std::string label;
  int total;
};

// 读取原容器并返回有标签的结果，不改输入；每一步累加都不能超出 int 的范围。
Summary summarize(const std::vector<int> &values) {
  int total = 0;
  for (int value : values)
    total += value;
  return {"exam", total};
}
} // namespace scores

int main() {
  using scores::summarize; // 只引入所需名称，作用域限于 main。
  const std::vector<int> values{18, 24};

  // summary 是独立对象，summarize 返回后仍能读取它的标签和总分。
  const scores::Summary summary = summarize(values);

  assert(summary.total == 42);

  std::cout << summary.label << " total=" << summary.total << '\n';
}
