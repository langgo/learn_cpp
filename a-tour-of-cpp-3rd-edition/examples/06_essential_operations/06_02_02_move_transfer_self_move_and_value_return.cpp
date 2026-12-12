// 对应《A Tour of C++》第三版 §6.2.2；书内第 76 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class RawBuffer {
public:
    RawBuffer() noexcept = default;
    explicit RawBuffer(std::size_t size) : elements_{size ? new double[size]{} : nullptr}, size_{size} {}
    RawBuffer(std::initializer_list<double> values) : RawBuffer(values.size()) {
        std::size_t index = 0;
        for (double value : values) { elements_[index++] = value; }
    }
    RawBuffer(const RawBuffer& other) : RawBuffer(other.size_) {
        for (std::size_t index = 0; index < size_; ++index) { elements_[index] = other.elements_[index]; }
    }
    RawBuffer& operator=(const RawBuffer& other) {
        RawBuffer fresh{other}; // 构造副本后交换，连自赋值也保持正确。
        swap(fresh);
        return *this;
    }
    RawBuffer(RawBuffer&& other) noexcept : elements_{other.elements_}, size_{other.size_} {
        other.elements_ = nullptr; other.size_ = 0; // 本类明确保证移动后源对象为空。
    }
    RawBuffer& operator=(RawBuffer&& other) noexcept {
        if (this == &other) { return *this; } // 自移动保留原值。
        delete[] elements_;
        elements_ = other.elements_; size_ = other.size_;
        other.elements_ = nullptr; other.size_ = 0;
        return *this;
    }
    ~RawBuffer() { delete[] elements_; }
    void swap(RawBuffer& other) noexcept {
        using std::swap;
        swap(elements_, other.elements_); swap(size_, other.size_);
    }
    double& operator[](std::size_t index) { assert(index < size_); return elements_[index]; }
    const double& operator[](std::size_t index) const { assert(index < size_); return elements_[index]; }
    std::size_t size() const noexcept { return size_; }
    const double* data() const noexcept { return elements_; }
private:
    double* elements_ = nullptr;
    std::size_t size_ = 0;
};

RawBuffer operator+(const RawBuffer& left, const RawBuffer& right) {
    if (left.size() != right.size()) { throw std::invalid_argument{"size mismatch"}; }
    RawBuffer result(left.size());
    for (std::size_t index = 0; index < left.size(); ++index) { result[index] = left[index] + right[index]; }
    return result; // NRVO 可选；未消除时使用移动，不能返回局部引用。
}

int main() {
    RawBuffer source{1, 2};
    const double* storage = source.data();
    RawBuffer moved{std::move(source)};
    assert(moved.data() == storage && source.size() == 0 && source.data() == nullptr);
    RawBuffer target{8, 9, 10};
    target = std::move(moved);
    RawBuffer* alias = &target;
    target = std::move(*alias); // 通过别名验证自移动约定。
    assert(target.data() == storage && moved.size() == 0);
    std::cout << "transferred=" << target[0] << ',' << target[1] << ", source size=" << source.size() << '\n';
    const RawBuffer increment{3, 4};
    RawBuffer result;
    result = target + increment + increment;
    assert(std::abs(result[0] - 7) < 1e-10 && std::abs(result[1] - 10) < 1e-10);
    source = increment; // 本类移动后的源对象可以重新赋值。
    std::cout << "sum=" << result[0] << ',' << result[1] << ", reused size=" << source.size() << '\n';
    bool rejected = false;
    try { const auto invalid = result + RawBuffer{1}; (void)invalid; }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
    std::cout << "size mismatch rejected=" << std::boolalpha << rejected << '\n';
}
