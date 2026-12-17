/*
文件：examples/06_essential_operations/06_02_02_move_transfer_self_move_and_value_return.cpp
示例：数组所有权转移、自移动与按值运算结果
作用：验证移动保留数组地址、清空源对象、自移动保留值，并计算连续相加与拒绝大小不匹配。
知识点：
  - 移动把数组地址交给目标，并把源指针清空，避免两个对象都删除同一数组。
  - 先创建完整副本，再交换数组；创建副本失败时不修改原对象。
  - 本例把资源移动给另一个对象后，源对象为空；自移动赋值保留原值，其他类型不一定这样。
  - 返回局部结果对象，可以直接构造结果（NRVO）或移动；不能返回马上会失效的局部引用。
背景与标准：
  对应《A Tour of C++》第三版 §6.2.2；书内第 76 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 对象负责释放自己的 double 数组。空对象的 size_ 为 0，elements_ 为 nullptr。
// 把资源移动给另一个对象后，源对象变为空；自移动赋值则保留原值。
class RawBuffer {
public:
  RawBuffer() noexcept = default;

  explicit RawBuffer(std::size_t size)
      : elements_{size ? new double[size]{} : nullptr}, size_{size} {}

  RawBuffer(std::initializer_list<double> values) : RawBuffer(values.size()) {
    std::size_t index = 0;
    for (double value : values) {
      elements_[index++] = value;
    }
  }

  // 深拷贝数组，副本与源对象分别拥有存储。
  RawBuffer(const RawBuffer &other) : RawBuffer(other.size_) {
    for (std::size_t index = 0; index < size_; ++index) {
      elements_[index] = other.elements_[index];
    }
  }

  // 先准备完整副本，失败时不改目标；成功后交换数组并返回 *this。
  // 把对象赋给自己也有效。
  RawBuffer &operator=(const RawBuffer &other) {
    RawBuffer fresh{other}; // 先构造副本，再通过交换提交。

    // 交换后，fresh 持有目标原来的数组，离开函数时删除它；
    // 副本创建失败时还没有交换，目标对象不受影响。
    swap(fresh);
    return *this;
  }

  // 不申请新内存，也不抛异常；把源数组交给目标后，源指针清空、大小改成 0。
  RawBuffer(RawBuffer &&other) noexcept
      : elements_{other.elements_}, size_{other.size_} {
    other.elements_ = nullptr;
    other.size_ = 0;
  }

  // 删除目标原数组，再接收源数组，最后清空源对象；整个过程不抛异常。自移动时保留原值。
  RawBuffer &operator=(RawBuffer &&other) noexcept {
    if (this == &other) {
      return *this;
    }

    // 移动赋值要先释放目标已有数组，再接管源数组；移动构造则没有目标旧资源。
    delete[] elements_;
    elements_ = other.elements_;
    size_ = other.size_;
    other.elements_ = nullptr;
    other.size_ = 0;
    return *this;
  }

  ~RawBuffer() { delete[] elements_; }

  void swap(RawBuffer &other) noexcept {
    using std::swap;

    swap(elements_, other.elements_);
    swap(size_, other.size_);
  }

  // 两个下标重载都要求 index < size_；assert 是调试检查。
  double &operator[](std::size_t index) {
    assert(index < size_);
    return elements_[index];
  }

  const double &operator[](std::size_t index) const {
    assert(index < size_);
    return elements_[index];
  }

  std::size_t size() const noexcept { return size_; }

  // 这个地址只供使用，不把删除责任交给调用者；数组释放后不能再用，移动或交换可能改变谁负责释放它。
  const double *data() const noexcept { return elements_; }

private:
  double *elements_ = nullptr;
  std::size_t size_ = 0;
};

// 返回独立的逐元素和值，不修改输入；长度不同抛 invalid_argument。
RawBuffer operator+(const RawBuffer &left, const RawBuffer &right) {
  if (left.size() != right.size()) {
    throw std::invalid_argument{"size mismatch"};
  }

  // 用圆括号选取大小构造函数；花括号可能优先匹配 initializer_list，
  // 改变数组含义。
  RawBuffer result(left.size());
  for (std::size_t index = 0; index < left.size(); ++index) {
    result[index] = left[index] + right[index];
  }
  return result; // 编译器可以直接在结果位置创建对象（NRVO），否则用移动返回；不能返回局部对象的引用。
}

int main() {
  RawBuffer source{1, 2};
  const double *storage = source.data();

  // 地址相同验证这里转移了原数组，而不是重新分配后复制元素。
  RawBuffer moved{std::move(source)};

  assert(moved.data() == storage && source.size() == 0 &&
         source.data() == nullptr);

  RawBuffer target{8, 9, 10};
  target = std::move(moved);
  RawBuffer *alias = &target;
  target = std::move(*alias); // 通过别名验证自移动约定。

  assert(target.data() == storage && moved.size() == 0);

  std::cout << "transferred=" << target[0] << ',' << target[1]
            << ", source size=" << source.size() << '\n';

  const RawBuffer increment{3, 4};
  RawBuffer result;
  result = target + increment + increment;

  assert(std::abs(result[0] - 7) < 1e-10 && std::abs(result[1] - 10) < 1e-10);

  source = increment; // 本类移动后的源对象可以重新赋值。

  std::cout << "sum=" << result[0] << ',' << result[1]
            << ", reused size=" << source.size() << '\n';

  bool rejected = false;
  try {
    const auto invalid = result + RawBuffer{1};
    (void)invalid;
  } catch (const std::invalid_argument &) {
    rejected = true;
  }

  assert(rejected);

  std::cout << "size mismatch rejected=" << std::boolalpha << rejected << '\n';
}
