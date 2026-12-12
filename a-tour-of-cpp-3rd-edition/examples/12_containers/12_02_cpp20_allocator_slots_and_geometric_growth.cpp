// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §12.2，原书第 158—160 页。
#include <cassert>
import std;

class IntBuffer {
public:
    IntBuffer() = default;
    IntBuffer(const IntBuffer&) = delete;
    IntBuffer& operator=(const IntBuffer&) = delete;
    ~IntBuffer()
    {
        if (size_ != 0) std::destroy_n(elements_, size_);
        if (elements_) allocator_.deallocate(elements_, capacity_);
    }
    void reserve(std::size_t requested)
    {
        if (requested <= capacity_) return;
        // 先取得新存储；分配失败时旧存储仍由本对象拥有。
        int* replacement = allocator_.allocate(requested);
        for (std::size_t index = 0; index < size_; ++index)
            std::construct_at(replacement + index, elements_[index]);
        // int 的构造不抛异常；全部构造完成后再换用新存储。
        if (size_ != 0) std::destroy_n(elements_, size_);
        if (elements_) allocator_.deallocate(elements_, capacity_);
        elements_ = replacement;
        capacity_ = requested;
    }
    void push_back(int value)
    {
        if (size_ == capacity_) {
            const auto maximum = std::allocator_traits<std::allocator<int>>::max_size(allocator_);
            if (capacity_ > maximum / 2) throw std::length_error{"growth exceeds allocator limit"};
            reserve(capacity_ == 0 ? 8 : 2 * capacity_);
        }
        // 只有初始化成功后，该槽位才计入 size。
        std::construct_at(elements_ + size_, value);
        ++size_;
    }
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    int at(std::size_t index) const
    {
        if (index >= size_) throw std::out_of_range{"buffer index"};
        return elements_[index];
    }
private:
    std::allocator<int> allocator_;
    int* elements_{};
    std::size_t size_{};
    std::size_t capacity_{};
};

int main()
{
    IntBuffer values;
    values.push_back(0);
    assert(values.size() == 1 && values.capacity() == 8);
    std::cout << "size=" << values.size() << " capacity=" << values.capacity() << '\n';
    for (int value = 1; value < 9; ++value) values.push_back(value);
    assert(values.size() == 9 && values.capacity() == 16);
    for (std::size_t index = 0; index < values.size(); ++index)
        assert(values.at(index) == static_cast<int>(index));
    std::cout << "size=" << values.size() << " capacity=" << values.capacity() << '\n';
}
