/*
文件：examples/12_containers/12_02_cpp20_allocator_slots_and_geometric_growth.cpp
示例：区分已分配槽位与已构造元素
作用：自己申请整数存储，写入 0 到 8。检查容量先是 8、随后变成 16，并确认扩容没有丢掉原值。
知识点：
  - allocate 申请空间；construct_at 在指定位置创建元素，destroy_n 销毁元素。
  - size 是已经创建的元素数，capacity 是这块空间最多能放的元素数。
  - 本类第一次申请 8 个位置，以后翻倍；标准 vector 不保证这个增长倍数。
  - 本类负责释放空间，释放前先销毁已经创建的元素。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §12.2，原书第 158—160 页。
*/

#include <cassert>

import std;

// 本类负责释放整数存储，禁止复制。size_ 不能超过 capacity_，只有前 size_ 个位置能当作元素使用。
// 这里只有 int；换成复制时可能抛异常的类型，还要清理新空间里已创建的对象。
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

    // 让空间至少能放 requested 个整数，但不增加元素数；申请失败时原空间和原值还在。
    void reserve(std::size_t requested)
    {
        if (requested <= capacity_) return;

        // 先申请新空间；申请失败也不会丢掉本类负责释放的旧空间。
        int* replacement = allocator_.allocate(requested);
        for (std::size_t index = 0; index < size_; ++index)
            std::construct_at(replacement + index, elements_[index]);

        // 复制 int 不会抛异常；把原值全部复制过去后，才释放旧空间并改用新空间。
        if (size_ != 0) std::destroy_n(elements_, size_);
        if (elements_) allocator_.deallocate(elements_, capacity_);
        elements_ = replacement;
        capacity_ = requested;
    }

    // 在末尾加一个整数；超过增长限制或申请失败时，原值和元素数都不变。
    void push_back(int value)
    {
        if (size_ == capacity_) {
            const auto maximum = std::allocator_traits<std::allocator<int>>::max_size(allocator_);
            if (capacity_ > maximum / 2) throw std::length_error{"growth exceeds allocator limit"};

            // 这里规定容量翻倍；不能据此认定标准 vector 也总是翻倍。
            reserve(capacity_ == 0 ? 8 : 2 * capacity_);
        }

        // 先在这个位置创建整数，再把它算进元素数。
        std::construct_at(elements_ + size_, value);
        ++size_;
    }

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }

    // 返回指定整数的副本；index >= size_ 时抛出 out_of_range，不能读取尚未创建元素的位置。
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
