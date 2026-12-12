// 对应《A Tour of C++》§4.6.2，移动容器；原书第 50 页。
// 来源说明：移动补全：保留资源接管与逐元素加法；两元素、自移动和错误数据是补充。
// 控制深复制与资源转移，明确自定义的移动后状态及返回值的拷贝省略。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <utility>

class Vector {
public:
    // 默认空对象无数组资源；后续析构和重新赋值均可正常执行。
    Vector() noexcept : elements_{nullptr}, size_{0} {}
    explicit Vector(std::size_t size) : elements_{new double[size]{}}, size_{size} {}
    Vector(std::initializer_list<double> values) : Vector(values.size()) {
        std::size_t index = 0;
        for (double value : values) { elements_[index++] = value; }
    }
    ~Vector() { delete[] elements_; }
    // 复制构造取得独立存储并复制元素，与仅接管指针的移动语义区分。
    Vector(const Vector& other) : Vector(other.size_) {
        for (std::size_t index = 0; index != size_; ++index) { elements_[index] = other.elements_[index]; }
    }
    Vector& operator=(const Vector& other) {
        // 复制赋值先构造临时副本；失败不改变目标，成功后通过不抛异常的交换提交。
        Vector temporary(other);
        // 交换后 temporary 持有目标旧资源，离开函数时自动释放；同样支持自复制赋值。
        swap(temporary);
        return *this;
    }
    // 右值引用允许修改源状态；只接管已有数组，不逐元素复制，也不重新分配。
    Vector(Vector&& other) noexcept : elements_{other.elements_}, size_{other.size_} {
        // 移动完成后把源设为空，避免源析构再次释放同一数组。
        // “大小为零”是本自定义 Vector 的明确契约，不能推广为所有标准容器在移动后的保证。
        other.elements_ = nullptr;
        other.size_ = 0;
    }
    Vector& operator=(Vector&& other) noexcept {
        // 移动赋值先检查自移动，避免先删除自己仍要接管的数组。
        if (this != &other) {
            delete[] elements_;
            elements_ = other.elements_;
            size_ = other.size_;
            other.elements_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }
    // 只交换指针与大小，保持每个拥有者的表示一致，不分配存储、不复制元素。
    void swap(Vector& other) noexcept {
        std::swap(elements_, other.elements_);
        std::swap(size_, other.size_);
    }
    double& operator[](std::size_t index) {
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    const double& operator[](std::size_t index) const {
        if (index >= size_) { throw std::out_of_range{"Vector index"}; }
        return elements_[index];
    }
    std::size_t size() const noexcept { return size_; }
    // 观察指针用于验证资源身份，使用者不负责 delete；所有权转移后要跟随新拥有者生命周期。
    const double* data() const noexcept { return elements_; }
private:
    double* elements_;
    std::size_t size_;
};

class VectorSizeMismatch : public std::invalid_argument {
public:
    VectorSizeMismatch() : std::invalid_argument{"Vector size mismatch"} {}
};

// 输入按 const 引用借用，避免复制大操作数；大小不匹配时用专用异常拒绝计算。
Vector operator+(const Vector& left, const Vector& right) {
    if (left.size() != right.size()) { throw VectorSizeMismatch{}; }
    Vector result(left.size());
    for (std::size_t index = 0; index != left.size(); ++index) { result[index] = left[index] + right[index]; }
    // 按值返回局部对象：允许 NRVO，未省略时可选择移动；不能返回局部引用。
    // 不要改成 return std::move(result)，它可能妨碍 NRVO；也不应断言固定移动次数。
    return result;
}

int main() {
    Vector source{1, 2};
    const double* storage = source.data();
    // std::move 只改变表达式的值类别，真正转移由移动构造完成；具名 source 本身仍是对象。
    Vector moved{std::move(source)};
    // 核对自定义源对象的空状态和同一数组被目标接管，不打印或假定地址数值。
    assert(source.size() == 0 && moved.data() == storage);
    Vector destination{9};
    // 对已有目标使用移动赋值，须先清理目标原来的数组，不能只复制源指针覆盖它。
    destination = std::move(moved);
    assert(moved.size() == 0 && destination.data() == storage);
    Vector& alias = destination;
    // 经别名触发自移动，检查上面的保护确实维持此 Vector 的有效状态。
    destination = std::move(alias);
    assert(destination.size() == 2);
    // 移动后的源仍可重新赋值，这里从临时容器接管新数组。
    source = Vector{3, 4};
    const Vector third{5, 6};
    // 两次加法生成中间结果；返回值可能被直接构造，结果只验证数值，不验证移动次数。
    const Vector result = destination + source + third;
    assert(std::abs(result[0] - 9) < 1e-10 && std::abs(result[1] - 12) < 1e-10);
    std::cout << "moved-from size=" << moved.size() << '\n';
    std::cout << "reused source=" << source[0] << ',' << source[1] << '\n';
    std::cout << "sum=" << result[0] << ',' << result[1] << '\n';
    try {
        (void)(result + Vector{1});
    } catch (const VectorSizeMismatch& error) {
        std::cout << error.what() << '\n';
    }
}
