/*
文件：examples/04_error_handling/04_06_invariants_and_raii_at_exception_boundaries.cpp
示例：任务不变式与异常边界的自动资源释放
作用：让 unique_ptr 创建工作量为 2 的 Job，再主动抛出工作失败，观察 Job
先释放、main 后捕获。 知识点：
  - Job 只接受正工作量，否则创建失败并抛出异常。
  - unique_ptr 离开作用域时负责删除 Job，异常导致退出也一样。
  - 发现错误、释放资源、处理错误可以由不同函数分别完成。
背景与标准：
  对应《A Tour of C++》第三版 §4.6；书内第 51 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

// Job 创建成功后工作量一定大于零；units 非正就抛出 invalid_argument。
class Job {
public:
  explicit Job(int units) : units_{units} {
    if (units <= 0)
      throw std::invalid_argument{"nonpositive job size"};

    std::cout << "acquire job\n";
  }

  ~Job() { std::cout << "release job\n"; }

  Job(const Job &) = delete;

  Job &operator=(const Job &) = delete;

  int units() const noexcept { return units_; }

private:
  int units_;
};

// 创建一个 Job 并由本地 unique_ptr 管理，随后抛出工作失败；退出函数时先删除
// Job。
void work() {
  // unique_ptr 负责删除 Job，不用在 catch 中再写 delete。
  auto job = std::make_unique<Job>(2);

  assert(job->units() == 2);

  // 因异常退出时先析构 unique_ptr，它删除 Job，之后 main 才进入 catch。
  throw std::runtime_error{"work incomplete"};
}

int main() {
  try {
    work();
  } catch (const std::runtime_error &error) {
    std::cout << "boundary " << error.what() << '\n';
  }
}
