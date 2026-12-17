/*
文件：examples/06_essential_operations/06_03_memory_thread_and_lock_resource_handles.cpp
示例：内存、线程与锁的 RAII 句柄
作用：工作线程设置心跳，函数返回初始化容器，在线程汇合后验证结果和独占整数。
知识点：
  - unique_ptr 释放整数、vector 释放元素，lock_guard 离开作用域时解锁。
  - jthread 析构时请求停止并汇合，线程句柄可以移动而不能复制。
  -
线程结束前，捕获的对象不能销毁；等待线程结束（汇合）后，主线程才能安全读取这里的结果。
背景与标准：
  对应《A Tour of C++》第三版 §6.3；书内第 78 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

// 让 workers 保存这个工作线程，再返回四个 777；函数返回不代表线程已经结束。
// 线程结束前，heartbeat 和 mutex 必须还在；读取 heartbeat
// 时要使用同一把锁，或先等待线程结束（汇合）。
std::vector<int> initialize(std::vector<std::jthread> &workers, int &heartbeat,
                            std::mutex &mutex) {
  std::jthread worker{[&heartbeat, &mutex] {
    std::lock_guard<std::mutex> lock{mutex}; // 作用域结束时自动解锁。
    heartbeat = 1;
  }};
  workers.push_back(std::move(worker)); // 线程句柄不能复制，转移给容器。
  return std::vector<int>(4, 777);
}

int main() {
  int heartbeat = 0;
  std::mutex mutex;

  // object 负责释放这个整数，离开 main 时会自动删除它，不必再写 delete。
  auto object = std::make_unique<int>(42);
  std::vector<int> values;
  {
    std::vector<std::jthread> workers;
    values = initialize(workers, heartbeat, mutex);
  } // jthread 析构时等待线程结束，然后主线程才读取 heartbeat。

  // 此处线程已经汇合；若只在工作线程加锁而主线程提前无锁读取，仍可能发生数据竞争。
  assert(heartbeat == 1 && values.size() == 4 && *object == 42);

  for (int value : values) {
    assert(value == 777);
  }

  std::cout << "heartbeat=" << heartbeat << ", values=" << values.size()
            << " x " << values[0] << '\n';
  std::cout << "owned object=" << *object << '\n';
}
